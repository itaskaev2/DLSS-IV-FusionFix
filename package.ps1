<#
.SYNOPSIS
    Packs the player's download: a zip that unpacks over a GTA IV folder that already has FusionFix.
.DESCRIPTION
    Takes the release pair this tree just built (build.ps1 -Release and build-host.ps1 -Release), the vendor runtime
    files (tools\fetch-runtime.ps1 and tools\fetch-xess.ps1 -Runtime) and the licences, and writes
    dist\DLSS-IV-<version>-FusionFix.zip with this layout, relative to the folder that holds GTAIV.exe:

        plugins\DLSS-IV.asi            the mod, beside FusionFix's own .asi
        plugins\DLSS-IV.cfg            its settings (the frame generation section is left out: this build has none)
        DLSSIV\dlssiv-helper.exe       the 64-bit helper that runs DLSS, FSR and XeSS
        DLSSIV\nvngx_dlss.dll          NVIDIA DLSS 310.9.16
        DLSSIV\amd_fidelityfx_loader_dx12.dll, amd_fidelityfx_upscaler_dx12.dll, amd_ags_x64.dll
                                       AMD FSR SDK 2.4.0 (FSR 4.1.2 / 3.1.6)
        DLSSIV\libxess.dll             Intel XeSS 3.0.2
        DLSSIV\licenses\               Apache-2.0, NOTICE and every vendor licence
        DLSSIV\uninstall.cmd           removes the mod again
        DLSS-IV-README.txt             install, settings and removal

    The mod needs FusionFix with Graphics API = Vulkan, which brings DXVK 3.1.x as vulkan.dll. The package does not
    carry DXVK or FusionFix and changes no FusionFix file.

    Every input is checked before anything is written: the .asi is x86 and the helper x64, both carry the same version,
    and each vendor file has its pinned size, hash and a valid vendor signature. The AMD pins below are in the form
    tools\ffx_pin.py reads. (The .asi and the helper also check each other's build id when they connect.)
.PARAMETER OutDir
    Where the zip goes. Defaults to dist\ under the repository.
.EXAMPLE
    .\build.ps1 -Release; .\build-host.ps1 -Release; .\package.ps1
#>
param([string]$OutDir = '')
$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
if (-not $OutDir) { $OutDir = Join-Path $root 'dist' }

# THE VENDOR FILES THE PACKAGE CARRIES (sizes and hashes as tools\fetch-runtime.ps1 and tools\fetch-xess.ps1 pin them)
$runtime = @(
    @{ name = 'nvngx_dlss.dll'; bytes = 58956912; md5 = 'DC1A83569DCBE51823C1B108A9EDE468'; src = 'external\ngx\runtime' }
    @{ name = 'amd_fidelityfx_loader_dx12.dll'; bytes = 39184; md5 = '08561837C75E2F9374E48B2320F473B2'; src = 'external\ffx' }
    @{ name = 'amd_fidelityfx_upscaler_dx12.dll'; bytes = 57664272; md5 = 'C9B73B38F9F2744C7096DE53429DB6EB'; src = 'external\ffx' }
    @{ name = 'amd_ags_x64.dll'; bytes = 179408; md5 = '9352802FAE8E6FF020AFD9257F33AF23'; src = 'external\ffx' }
    @{ name = 'libxess.dll'; bytes = 77795704; md5 = ''; sha256 = '251659DD84A3E84DE67C886A4186E01F3ECA49B00641906FE38BB6B807E5D5B7'; src = 'external\xess' }
)
$licences = [ordered]@{
    'LICENSE.txt'                     = 'LICENSE'
    'NOTICE.txt'                      = 'NOTICE'
    'LICENSE-NVIDIA-DLSS-SDK.txt'     = 'external\ngx\LICENSE-NVIDIA-DLSS-SDK.txt'
    'LICENSE-Intel-XeSS.txt'          = 'external\xess\LICENSE-Intel-XeSS.txt'
    'LICENSE-AMD-FidelityFX-SDK.txt'  = 'external\ffx\LICENSE-AMD-FidelityFX-SDK.txt'
    'LICENSE-AMD-AGS.txt'             = 'external\ffx\LICENSE-AMD-AGS.txt'
    'LICENSE-AMD-FSR1.txt'            = 'source\shaders\LICENSE-AMD-FSR1.txt'
    'LICENSE-DLSS5-Feeder.txt'        = 'source\transport\LICENSE-DLSS5-Feeder.txt'
    'LICENSE-DXVK.txt'                = 'external\dxvk\LICENSE-DXVK.txt'
}

function Get-PeMachine([string]$path) {
    $b = [IO.File]::ReadAllBytes($path)
    $pe = [BitConverter]::ToInt32($b, 0x3C)
    return [BitConverter]::ToUInt16($b, $pe + 4)
}

# 1. the pair
$asi = Join-Path $root 'DLSS-IV.asi'
$exe = Join-Path $root 'host\dlssiv-helper.exe'
foreach ($p in $asi, $exe) { if (-not (Test-Path $p)) { throw "missing ${p}: run .\build.ps1 -Release and .\build-host.ps1 -Release first" } }
if ((Get-PeMachine $asi) -ne 0x014C) { throw 'DLSS-IV.asi is not a 32-bit (x86) image' }
if ((Get-PeMachine $exe) -ne 0x8664) { throw 'dlssiv-helper.exe is not a 64-bit (x64) image' }
$ver = (Get-Item $asi).VersionInfo.ProductVersion
$hostVer = (Get-Item $exe).VersionInfo.ProductVersion
if (-not $ver -or $ver -ne $hostVer) { throw "the .asi says version '$ver' and the helper '$hostVer': build both from the same tree" }
if ((Get-Item $asi).LastWriteTimeUtc -lt (Get-Item (Join-Path $root 'source\DLSS-IV.cpp')).LastWriteTimeUtc) { throw 'DLSS-IV.asi is older than its source: build again' }

# 2. the vendor files
foreach ($r in $runtime) {
    $p = Join-Path $root (Join-Path $r.src $r.name)
    if (-not (Test-Path $p)) { throw "missing ${p}: run .\tools\fetch-runtime.ps1 and .\tools\fetch-xess.ps1 -Runtime" }
    if ((Get-Item $p).Length -ne $r.bytes) { throw "$($r.name) is $((Get-Item $p).Length) bytes, the pin says $($r.bytes)" }
    if ($r.md5 -and (Get-FileHash $p -Algorithm MD5).Hash -ne $r.md5) { throw "$($r.name) does not have the pinned MD5" }
    if ($r.sha256 -and (Get-FileHash $p -Algorithm SHA256).Hash -ne $r.sha256) { throw "$($r.name) does not have the pinned SHA-256" }
    if ((Get-AuthenticodeSignature $p).Status -ne 'Valid') { throw "$($r.name) has no valid vendor signature" }
}
& (Join-Path $root 'tools\fetch-runtime.ps1') -Check | Out-Null
if ($LASTEXITCODE -ne 0) { throw 'tools\fetch-runtime.ps1 -Check failed' }

# 3. stage
$stage = Join-Path $OutDir 'stage'
if (Test-Path $stage) { Remove-Item $stage -Recurse -Force }
$plug = New-Item -ItemType Directory -Force (Join-Path $stage 'plugins')
$host_ = New-Item -ItemType Directory -Force (Join-Path $stage 'DLSSIV')
$lic = New-Item -ItemType Directory -Force (Join-Path $host_ 'licenses')
Copy-Item $asi (Join-Path $plug 'DLSS-IV.asi')
Copy-Item $exe (Join-Path $host_ 'dlssiv-helper.exe')
foreach ($r in $runtime) { Copy-Item (Join-Path $root (Join-Path $r.src $r.name)) (Join-Path $host_ $r.name) }
foreach ($k in $licences.Keys) {
    $p = Join-Path $root $licences[$k]
    if (-not (Test-Path $p)) { throw "missing licence file $p" }
    Copy-Item $p (Join-Path $lic $k)
}

# the cfg: written from the description built into the .asi by ASI Settings' reference writer (tools\settings\default-cfg.cpp),
# so it is the same text FusionFix's menu and FusionFixHub write. Built here with the x64 tools of the same Visual Studio.
$vsw = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vsRoot = $env:DLSSIV_VSROOT
if (-not $vsRoot -and (Test-Path $vsw)) { $vsRoot = (& $vsw -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1) }
$vcvars64 = Join-Path $vsRoot 'VC\Auxiliary\Build\vcvars64.bat'
if (-not (Test-Path $vcvars64)) { throw "vcvars64.bat not found under '$vsRoot': the default cfg cannot be made" }
$toolDir = New-Item -ItemType Directory -Force (Join-Path $root 'obj\tools')
$tool = Join-Path $toolDir 'default-cfg.exe'
$toolOut = & cmd.exe /c "`"$vcvars64`" >nul 2>&1 && cl /nologo /std:c++20 /EHsc /utf-8 /O2 `"$(Join-Path $root 'tools\settings\default-cfg.cpp')`" /Fo:`"$(Join-Path $toolDir 'default-cfg.obj')`" /Fe:`"$tool`"" 2>&1
if ($LASTEXITCODE -ne 0) { $toolOut | ForEach-Object { Write-Host $_ }; throw 'tools\settings\default-cfg.cpp did not build' }
& $tool $asi (Join-Path $plug 'DLSS-IV.cfg')
if ($LASTEXITCODE -ne 0) { throw 'default-cfg could not write the cfg' }
foreach ($k in 'upscaler', 'quality', 'preset', 'sharpness', 'hdr', 'threaded', 'cfg_live') {
    if (-not (Select-String -Path (Join-Path $plug 'DLSS-IV.cfg') -Pattern "^$k = " -Quiet)) { throw "the packaged cfg has no $k" }
}
if (Select-String -Path (Join-Path $plug 'DLSS-IV.cfg') -Pattern '^fg' -Quiet) { throw 'a frame generation key is in the packaged cfg' }

Copy-Item (Join-Path $root 'packaging\README-player.txt') (Join-Path $stage 'DLSS-IV-README.txt')
Copy-Item (Join-Path $root 'packaging\uninstall.cmd') (Join-Path $host_ 'uninstall.cmd')

# 4. zip, and a hash list beside it
New-Item -ItemType Directory -Force $OutDir | Out-Null
$zip = Join-Path $OutDir ("DLSS-IV-{0}-FusionFix.zip" -f $ver)
if (Test-Path $zip) { Remove-Item $zip -Force }
Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $zip -CompressionLevel Optimal
$sums = Get-ChildItem $stage -Recurse -File | Sort-Object FullName | ForEach-Object {
    '{0}  {1}' -f (Get-FileHash $_.FullName -Algorithm SHA256).Hash.ToLower(), $_.FullName.Substring($stage.Length + 1).Replace('\', '/')
}
$sums += '{0}  {1}' -f (Get-FileHash $zip -Algorithm SHA256).Hash.ToLower(), (Split-Path $zip -Leaf)
[IO.File]::WriteAllLines((Join-Path $OutDir 'SHA256SUMS.txt'), [string[]]$sums)
Write-Host ("  {0}  {1:N1} MB" -f $zip, ((Get-Item $zip).Length / 1MB)) -ForegroundColor Green
Write-Host "  $(Join-Path $OutDir 'SHA256SUMS.txt')"
