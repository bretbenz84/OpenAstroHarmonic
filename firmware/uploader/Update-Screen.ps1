# Local Windows CNG pairing. Usage in firmware/touch/README.md
[CmdletBinding()]
param(
 [Parameter(Mandatory)][string]$Port,
 [Parameter(Mandatory)][string]$MountId,
 [Parameter(Mandatory)][string]$ScreenMac,
 [string]$KeyName,
 [string]$Image,
 [switch]$Reinstall,
 [switch]$CheckOnly
)
$ErrorActionPreference='Stop'
function Get-HexString([byte[]]$Data){[BitConverter]::ToString($Data).Replace('-','')}
function Get-PanelResponse([string]$Text){
 $wire.Write($Text)
 $wire.ReadTo('#')
}
function Confirm-PanelResponse([string]$Text,[string]$Expected) {
 $actual=Get-PanelResponse $Text
 if($actual -cne $Expected){throw "Expected $Expected, got $actual"}
}
function Get-PanelStatus {
 $fields=(Get-PanelResponse ':XUP#').Split(',')
 if($fields.Length -ne 7 -or $fields[0] -ne 'C3' -or $fields[5] -ne $ScreenMac){throw "Panel mismatch or no reply ($fields)"}
 return $fields
}
function Send-PanelFrame([byte[]]$Data){
 $wire.Write('!'+[Convert]::ToBase64String($Data)+"`n")
 $wire.ReadTo('#')
}
$ScreenMac=$ScreenMac.Replace(':','')
if(!$CheckOnly){
 if(!$Image -or !$KeyName){throw 'Supply image and signing key name'}
 $bin=[IO.File]::ReadAllBytes((Resolve-Path -LiteralPath $Image).Path)
 $size=$bin.Length
 $sha=[Security.Cryptography.SHA256]::Create()
 if($size -lt 65536 -or $size -gt 0x140000 -or $bin[0] -ne 233 -or
    $bin[12] -ne 5 -or $bin[13] -ne 0 -or $bin[23] -ne 1 -or
    ![Text.Encoding]::ASCII.GetString($bin).Contains('OAH-C3-PANEL-OTA-v1') -or
    (Get-HexString $sha.ComputeHash($bin,0,$size-32)) -ne (Get-HexString $bin[($size-32)..($size-1)])){
     throw 'Expected an intact OTA-enabled screen application'
 }
 $id=Get-HexString $bin[176..183]
 $head=[byte[]]([Text.Encoding]::ASCII.GetBytes('OAEC3V01')+[BitConverter]::GetBytes([int]$size)+$sha.ComputeHash($bin))
 $key=[Security.Cryptography.CngKey]::Open($KeyName)
 $signer=[Security.Cryptography.ECDsaCng]::new($key)
 try{$header=[byte[]]($head+$signer.SignHash($sha.ComputeHash($head)))}finally{$signer.Dispose();$key.Dispose();$sha.Dispose()}
 if($header.Length -ne 108){throw 'Invalid signing key'}
}
$wire=[System.IO.Ports.SerialPort]::new($Port,19200)
$wire.DtrEnable=$false
$wire.RtsEnable=$false
$wire.ReadTimeout=14000
$wire.WriteTimeout=3000
try{
 $wire.Open()
 Start-Sleep -Milliseconds 500
 $wire.DiscardInBuffer()
 Confirm-PanelResponse ':GVP#' 'OpenAstroTracker'
 $info=(Get-PanelResponse ':XUI#').Split(',')
 if($info[0] -cne $MountId -or $info[2] -ne 'V'){throw 'Wrong controller or unconfirmed mount firmware'}
 if(!(Get-PanelResponse ':GX#').StartsWith('Parked,------,')){throw 'Park first'}
 $old=Get-PanelStatus
 Write-Output "Screen $old"
 if($CheckOnly){return}
 if($old[1] -notin @('1','7')){throw 'Screen busy or trial pending'}
 if(!$Reinstall -and $id -eq $old[6]){throw 'This build is already active'}
 Confirm-PanelResponse ':XUT#' 'SWITCH460800'
 Start-Sleep -Milliseconds 90
 $wire.BaudRate=460800
 Confirm-PanelResponse "!FAST`n" 'HEADER'
 $answer=Send-PanelFrame $header
 $last=0
 for($i=0;$i -lt $size;$i+=$n){
    if($answer -cne "NEXT,$i"){throw "At $i got $answer"}
    $n=[Math]::Min(180,$size-$i)
    $buf=[byte[]]::new($n+4)
    [BitConverter]::GetBytes([int]$i).CopyTo($buf,0)
    [Array]::Copy($bin,$i,$buf,4,$n)
    $answer=Send-PanelFrame $buf
    $pct=[int][Math]::Floor(100*($i+$n)/$size)
    if($pct -ge $last+5 -or $pct -eq 100){Write-Output "$pct% transferred";$last=$pct}
 }
 if($answer -cne 'VERIFIED'){throw "Image verification failed ($answer)"}
 Confirm-PanelResponse "!COMMIT`n" 'REBOOT'
 $wire.BaudRate=19200
 Start-Sleep -Seconds 7
 # A trial that cannot see valid controller status should revert at 45 s.
 # Inspect the running slot after the grace window even if a probe missed.
 $new=$null
 $timer=[Diagnostics.Stopwatch]::StartNew()
 do {
    try {
        $new=Get-PanelStatus
        if($new[1] -eq '1'){break}
    } catch {
        if($_.Exception.Message -notlike '*C3_LINK*'){throw}
    }
    Start-Sleep -Seconds 5
 } while($timer.Elapsed.TotalSeconds -lt 60)
 if(!$new){throw 'No screen reply after boot. Check power and inspect the running slot before another upload.'}
 if($new[2] -eq $old[2] -and $new[6] -eq $old[6]){throw 'Previous screen firmware still active. Trial was not accepted.'}
 if($new[1] -ne '1' -or $new[2] -eq $old[2] -or $new[6] -ne $id){throw "Screen boot unconfirmed ($new)"}
 Write-Output "Verified screen build $id on slot $($new[2])"
}finally{$wire.Dispose()}
