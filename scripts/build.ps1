$ErrorActionPreference = 'Stop'
Push-Location (Split-Path $PSScriptRoot -Parent)
$oldHome = $env:UFBT_HOME
try {
    & .\scripts\build-pc.cmd
    if ($LASTEXITCODE) { throw 'PC build failed' }
    $env:UFBT_HOME = (Resolve-Path .tools\ufbt).Path
    Push-Location flipper
    try {
        & ..\.venv\Scripts\ufbt.exe
        if ($LASTEXITCODE) { throw 'Flipper build failed' }
    } finally {
        Pop-Location
    }
    Copy-Item -LiteralPath 'flipper\dist\vicelink.fap' -Destination 'dist\vicelink.fap'
} finally {
    $env:UFBT_HOME = $oldHome
    Pop-Location
}
