param([string]$Python = 'python')
$ErrorActionPreference = 'Stop'
Push-Location (Split-Path $PSScriptRoot -Parent)
$oldHome = $env:UFBT_HOME

function Get-ViceLinkDependency([string]$Url, [string]$File, [string]$Sha256) {
    if (Test-Path -LiteralPath $File) {
        if ((Get-FileHash -LiteralPath $File).Hash -eq $Sha256) { return }
        throw "Checksum mismatch for $File. Inspect and remove the incorrect download before retrying."
    }
    $partial = "$File.part"
    & curl.exe --fail --location --show-error --retry 3 --connect-timeout 30 --continue-at - --output $partial $Url
    if ($LASTEXITCODE) { throw "Download failed. Rerun setup to resume $File." }
    if ((Get-FileHash -LiteralPath $partial).Hash -ne $Sha256) { throw "Checksum mismatch for $partial" }
    Move-Item -LiteralPath $partial -Destination $File
}

try {
    New-Item -ItemType Directory -Force .tools | Out-Null
    if (!(Test-Path .venv\Scripts\python.exe)) {
        & $Python -m venv .venv
        if ($LASTEXITCODE) { throw 'Python 3.11+ is required' }
    }
    & .\.venv\Scripts\python.exe -m pip install --disable-pip-version-check ufbt==0.2.6 pyserial==3.5
    if ($LASTEXITCODE) { throw 'Could not install uFBT' }

    $vise = 'https://raw.githubusercontent.com/letilav0/VISE/v0.9.7/sdk/include'
    Get-ViceLinkDependency "$vise/vise.h" '.tools/vise.h' 'E8956C8A520F7B3CDE3E92D83B610C3C504784583F7CFB638F90F392158FAE17'
    Get-ViceLinkDependency "$vise/vise.hpp" '.tools/vise.hpp' '80AD9D091BBD4CA05745DDB5136C1CBBD068D588879A151B1DEBD99393CA95C9'
    $env:UFBT_HOME = Join-Path $PWD '.tools\ufbt'
    $sdk = 'https://github.com/Next-Flip/Momentum-Firmware/releases/download/mntm-012/flipper-z-f7-sdk-mntm-012.zip'
    Get-ViceLinkDependency $sdk '.tools/f7.zip' 'C90530C3E0AA7BC4356B8521DF20D23D7B4A5435AB58A2530FFB696200408CC2'
    & .\.venv\Scripts\ufbt.exe update --hw-target f7 --local (Resolve-Path .tools\f7.zip).Path
    if ($LASTEXITCODE) { throw 'Momentum SDK setup failed' }

    $toolchain = Join-Path $env:UFBT_HOME 'toolchain'
    $install = Join-Path $toolchain 'x86_64-windows'
    if (!(Test-Path -LiteralPath $install)) {
        $base = 'gcc-arm-none-eabi-12.3-x86_64-windows-flipper'
        Get-ViceLinkDependency "https://update.flipperzero.one/builds/toolchain/$base-39.zip" '.tools/chain.zip' '33DE65DB5700E18B9AECB4ABCFCCA0A3456E02B13B5E7D58E5589D71D469A23F'
        Add-Type -AssemblyName System.IO.Compression.FileSystem
        New-Item -ItemType Directory -Force $toolchain | Out-Null
        [IO.Compression.ZipFile]::ExtractToDirectory((Resolve-Path .tools\chain.zip).Path, $toolchain)
        Rename-Item -LiteralPath (Join-Path $toolchain $base) -NewName 'x86_64-windows'
    }
    if ((Get-Content -LiteralPath "$install\VERSION" -Raw).Trim() -ne '39') {
        throw 'Expected Flipper toolchain 39.'
    }
    Write-Output 'Ready. Run scripts\build.ps1'
} finally {
    $env:UFBT_HOME = $oldHome
    Pop-Location
}
