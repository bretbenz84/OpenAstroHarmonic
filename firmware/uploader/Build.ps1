$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$dot="$HOME\AppData\Local\Microsoft\dotnet"
$fw="$env:windir\Microsoft.NET\Framework\v4.0.30319"
$flags=@('/nologo','/noconfig','/nostdlib+','/platform:x86','/optimize+','/deterministic+','/langversion:latest')
foreach($lib in 'mscorlib','System','System.Core','System.Windows.Forms','System.Drawing','System.Web.Extensions'){
 $flags+="/reference:$fw\$lib.dll"
}
& "$dot\dotnet.exe" "$dot\sdk\8.0.428\Roslyn\bincore\csc.dll" @flags /target:winexe /out:OAEFirmwareManager.exe LocalBoard.cs Protocol.cs Manager.cs
if($LASTEXITCODE){throw 'Manager compilation failed'}
& "$dot\dotnet.exe" "$dot\sdk\8.0.428\Roslyn\bincore\csc.dll" @flags /target:exe /out:PackageTool.exe LocalBoard.cs Protocol.cs PackageTool.cs
if($LASTEXITCODE){throw 'Package tool compilation failed'}
