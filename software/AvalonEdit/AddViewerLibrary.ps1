$ErrorActionPreference='Stop'
$src=Join-Path $PSScriptRoot 'ICSharpCode.AvalonEdit.dll'
$dst='C:\Program Files (x86)\OATControl\ICSharpCode.AvalonEdit.dll'
$expected='202A4719E4B879DA67445AB50901D80A259F8680B5D16BC0F929E0A6F6FAD199'
if((Get-FileHash -LiteralPath $src).Hash -ne $expected){throw 'Unexpected library'}
[IO.File]::Copy($src,$dst,$false)
if((Get-FileHash -LiteralPath $dst).Hash -ne $expected){throw 'Copy verification failed'}
