# One-time provisioning for a NEW controller only. Never replace a paired key.
param([Parameter(Mandatory)][ValidatePattern('^[0-9a-fA-F]{12}$')][string]$Mac)
$ErrorActionPreference='Stop'
$Mac=$Mac.ToUpperInvariant()
$header=Join-Path $PSScriptRoot '..\esp32\src\UpdateKey.h'
$profile=Join-Path $PSScriptRoot 'LocalBoard.cs'
if((Test-Path $header) -or (Test-Path $profile)){throw 'Local pairing files already exist.'}
$name="OpenAstroWedgePA-$Mac"
# Check pre-rename key containers too, even if the local profile was lost.
if([Security.Cryptography.CngKey]::Exists("OpenAstroHarmonic-$Mac")){throw 'Existing key. Restore the matching pairing files.'}
if([Security.Cryptography.CngKey]::Exists($name)){throw 'Existing key. Restore the matching pairing files.'}
$key=[Security.Cryptography.CngKey]::Create([Security.Cryptography.CngAlgorithm]::ECDsaP256,$name)
try {
    $pub=$key.Export([Security.Cryptography.CngKeyBlobFormat]::EccPublicBlob)
    if($pub.Length -ne 72){throw 'Expected a P-256 public key'}
    $hex=[BitConverter]::ToString($pub).Replace('-','')
    $id="OAEUSB1-$Mac-"+[Guid]::NewGuid().ToString('N').Substring(0,16).ToUpperInvariant()
    $macBytes=([regex]::Matches($Mac,'..') | ForEach-Object {'0x'+$_.Value}) -join ','
    $point=(@(4)+$pub[8..71]) -join ','
    @"
#pragma once
#define OAE_USB_ID "$id"
#define OAE_TARGET_MAC {$macBytes}
static const uint8_t signingKey[] = {$point};
"@ | Set-Content -Encoding ASCII -LiteralPath $header
    @"
static class LocalBoard {
    internal const string KeyName="$name";
    internal const string Pub="$hex";
    internal const string Target="$id";
}
"@ | Set-Content -Encoding ASCII -LiteralPath $profile
} finally { $key.Dispose() }
