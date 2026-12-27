$ErrorActionPreference = 'Stop'
Push-Location (Split-Path $PSScriptRoot -Parent)
try {
    $pc = @('dist\ViceLink.exe', 'dist\ViceLink.asi')
    $files = $pc + 'dist\vicelink.fap'
    foreach ($item in $files) {
        if (!(Test-Path -LiteralPath $item -PathType Leaf)) { throw "Missing $item. Build first." }
    }
    $guides = @('LICENSE', 'docs\QUICKSTART.md', 'docs\TEST_PLAN.md', 'docs\TEST_PLAN.html')
    foreach ($suffix in 'pc', 'win64-mntm012') {
        $release = "dist\ViceLink-1.0.0-$suffix.zip"
        $contents = if ($suffix -eq 'pc') { $pc } else { $files }
        Get-FileHash -LiteralPath $contents -Algorithm SHA256 | ForEach-Object {
            "$($_.Hash)  $(Split-Path $_.Path -Leaf)"
        } | Set-Content -LiteralPath 'dist\SHA256SUMS.txt' -Encoding ascii
        Compress-Archive -LiteralPath ($contents + $guides + 'dist\SHA256SUMS.txt') -DestinationPath $release -Force
        Write-Output $release
    }
} finally {
    Pop-Location
}
