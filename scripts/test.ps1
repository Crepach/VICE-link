param([switch]$Usb)
$ErrorActionPreference = 'Stop'
Push-Location (Split-Path $PSScriptRoot -Parent)
try {
    & .\build\Host.exe
    if ($LASTEXITCODE) { throw 'Host guard tests failed' }
    & .\build\Protocol.exe
    if ($LASTEXITCODE) { throw 'Protocol test failed' }
    & .\build\Tests.exe
    if ($LASTEXITCODE) { throw 'Bridge tests failed' }

    # Host.exe refuses to start if a game session is already publishing.
    $hostTest = Start-Process -FilePath '.\build\Host.exe' -ArgumentList 'stream' -WindowStyle Hidden -PassThru
    try {
        Start-Sleep -Milliseconds 800
        if ($hostTest.HasExited) { throw 'Test host not available. Close the game and dashboard.' }
        & .\build\Tests.exe host
        if ($LASTEXITCODE) { throw 'Host integration failed' }
        if ($Usb) {
            & .\build\Tests.exe full
            if ($LASTEXITCODE) { throw 'Hardware integration failed' }
        }
    } finally {
        $hostTest.WaitForExit()
    }
    if ($hostTest.ExitCode) { throw 'Test host failed' }
    if ($Usb) {
        & .\build\Tests.exe usb
        if ($LASTEXITCODE) { throw 'USB demo / standby failed' }
    }
    $syncHost = Start-Process -FilePath '.\build\Host.exe' -ArgumentList 'sync' -WindowStyle Hidden -PassThru
    try {
        Start-Sleep -Milliseconds 700
        if ($syncHost.HasExited) { throw 'Close the live game before testing.' }
        & .\build\Tests.exe sync $syncHost.Id
        if ($LASTEXITCODE) { throw 'Relationship transfer test failed' }
    } finally {
        $syncHost.WaitForExit()
    }
    if ($syncHost.ExitCode) { throw 'Sync host failed' }
    $menuHost = Start-Process -FilePath '.\build\Host.exe' -ArgumentList 'menu' -WindowStyle Hidden -PassThru
    try {
        Start-Sleep -Milliseconds 700
        if ($menuHost.HasExited) { throw 'Menu host unavailable' }
        & .\build\Tests.exe menu $menuHost.Id
        if ($LASTEXITCODE) { throw 'Menu channel test failed' }
    } finally {
        $menuHost.WaitForExit()
    }
    if ($menuHost.ExitCode) { throw 'Menu host failed' }
    Write-Output 'PASS: all selected Vice Link tests' 
} finally {
    Pop-Location
}
