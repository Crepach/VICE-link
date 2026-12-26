$ErrorActionPreference = 'Stop'
Push-Location (Split-Path $PSScriptRoot -Parent)
try {
    $release = 'dist\ViceLink-0.8.1-win64-mntm012.zip'
    $files = @('dist\ViceLink.exe','dist\ViceLink.asi','dist\vicelink.fap')
    foreach ($item in $files) {
        if (!(Test-Path -LiteralPath $item -PathType Leaf)) { throw "Missing $item. Build first." }
    }
    Get-FileHash -LiteralPath $files -Algorithm SHA256 | ForEach-Object {
        "$($_.Hash)  $(Split-Path $_.Path -Leaf)"
    } | Set-Content -LiteralPath 'dist\SHA256SUMS.txt' -Encoding ascii
    $files += @('dist\SHA256SUMS.txt', 'docs\QUICKSTART.md', 'docs\TEST_PLAN.md')
    Compress-Archive -LiteralPath $files -DestinationPath $release -Force
    Write-Output $release
} finally {
    Pop-Location
}
