<#
.SYNOPSIS
    Fetches the vendor runtime files a player's package carries and the repository does not: NVIDIA's DLSS runtime and
    AMD's FSR runtime. Intel's libxess.dll comes from tools\fetch-xess.ps1 -Runtime.
.DESCRIPTION
    package.ps1 puts these files into the DLSSIV folder of the download. They are the vendors' own signed files, taken
    unmodified from the vendors' public GitHub repositories at fixed commits:

        external\ngx\runtime\nvngx_dlss.dll         NVIDIA/DLSS, DLSS 310.9.16 SDK, lib/Windows_x86_64/rel
        external\ffx\amd_fidelityfx_loader_dx12.dll    AMD FidelityFX SDK v2.4.0 (FSR 4.1.2), Kits/FidelityFX/signedbin
        external\ffx\amd_fidelityfx_upscaler_dx12.dll  the same
        external\ffx\amd_ags_x64.dll                   the same release, Kits/OpenSource/amd/ags

    Every file is held to a recorded size and SHA-256 (the AMD files also to the MD5 external\ffx\VERSION.txt records)
    and to a valid Authenticode signature from its vendor. A file that is already in place and passes is not fetched
    again. Nothing is written on a mismatch. All the destinations are git-ignored.

    The licences that travel with these files: external\ngx\LICENSE-NVIDIA-DLSS-SDK.txt (fetch-ngx.ps1),
    external\ffx\LICENSE-AMD-FidelityFX-SDK.txt and external\ffx\LICENSE-AMD-AGS.txt (committed).
.PARAMETER Check
    Verify what is on disk and download nothing. Exits non-zero when a file is missing or does not match.
.EXAMPLE
    .\tools\fetch-runtime.ps1
    .\tools\fetch-runtime.ps1 -Check
#>
param([switch]$Check)
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$root = Split-Path $PSScriptRoot -Parent

$nvRef  = '9981c6350dc58c0ce21f024fd65e31e851c31689'   # NVIDIA/DLSS "DLSS 310.9.16 SDK", 2026-10-16
$amdRef = '7539ae8b6568ad29ed78a753404351daf3b5cca7'   # GPUOpen-LibrariesAndSDKs/FidelityFX-SDK tag v2.4.0
$files = @(
    @{ dest = 'external\ngx\runtime\nvngx_dlss.dll'
       url  = "https://raw.githubusercontent.com/NVIDIA/DLSS/$nvRef/lib/Windows_x86_64/rel/nvngx_dlss.dll"
       bytes = 58956912; sha256 = 'D00B5B0AB29C3CA101B70C3A5ECB3A01B7EF33766A3383A28A18623083E6123E'; md5 = ''
       signer = 'NVIDIA' }
    @{ dest = 'external\ffx\amd_fidelityfx_loader_dx12.dll'
       url  = "https://raw.githubusercontent.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/$amdRef/Kits/FidelityFX/signedbin/amd_fidelityfx_loader_dx12.dll"
       bytes = 39184; sha256 = ''; md5 = '08561837C75E2F9374E48B2320F473B2'
       signer = 'Advanced Micro Devices' }
    @{ dest = 'external\ffx\amd_fidelityfx_upscaler_dx12.dll'
       url  = "https://raw.githubusercontent.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/$amdRef/Kits/FidelityFX/signedbin/amd_fidelityfx_upscaler_dx12.dll"
       bytes = 57664272; sha256 = ''; md5 = 'C9B73B38F9F2744C7096DE53429DB6EB'
       signer = 'Advanced Micro Devices' }
    @{ dest = 'external\ffx\amd_ags_x64.dll'
       url  = "https://raw.githubusercontent.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/$amdRef/Kits/OpenSource/amd/ags/amd_ags_x64.dll"
       bytes = 179408; sha256 = ''; md5 = '9352802FAE8E6FF020AFD9257F33AF23'
       signer = 'Advanced Micro Devices' }
)

function Test-RuntimeFile([string]$path, $f) {
    if (-not (Test-Path $path)) { return 'missing' }
    $len = (Get-Item $path).Length
    if ($len -ne $f.bytes) { return "$len bytes, expected $($f.bytes)" }
    if ($f.sha256) {
        $h = (Get-FileHash $path -Algorithm SHA256).Hash
        if ($h -ne $f.sha256) { return "SHA-256 $h, expected $($f.sha256)" }
    }
    if ($f.md5) {
        $h = (Get-FileHash $path -Algorithm MD5).Hash
        if ($h -ne $f.md5) { return "MD5 $h, expected $($f.md5)" }
    }
    $sig = Get-AuthenticodeSignature $path
    if ($sig.Status -ne 'Valid') { return "signature $($sig.Status)" }
    if ($sig.SignerCertificate.Subject -notmatch [regex]::Escape($f.signer)) { return "signed by $($sig.SignerCertificate.Subject), expected $($f.signer)" }
    return ''
}

$bad = 0
foreach ($f in $files) {
    $dest = Join-Path $root $f.dest
    $why = Test-RuntimeFile $dest $f
    if (-not $why) { Write-Host "  ok       $($f.dest)"; continue }
    if ($Check) { Write-Host "  BAD      $($f.dest): $why" -ForegroundColor Red; $bad++; continue }
    New-Item -ItemType Directory -Force (Split-Path $dest -Parent) | Out-Null
    $tmp = "$dest.download"
    Write-Host "  fetching $($f.url)"
    Invoke-WebRequest -Uri $f.url -OutFile $tmp -UseBasicParsing
    $why = Test-RuntimeFile $tmp $f
    if ($why) { Remove-Item $tmp -Force; Write-Host "  REFUSED  $($f.dest): $why" -ForegroundColor Red; $bad++; continue }
    Move-Item $tmp $dest -Force
    Write-Host "  wrote    $($f.dest)" -ForegroundColor Green
}
if ($bad) { Write-Host "$bad runtime file(s) missing or not the pinned ones." -ForegroundColor Red; exit 1 }
Write-Host "Runtime files in place (NVIDIA DLSS 310.9.16, AMD FSR SDK 2.4.0)."
exit 0
