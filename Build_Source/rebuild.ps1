# Build the Windows display layer in Standalone without accessing the board. 
param([string]$Bin='D:\Study\skills\tools\octave\octave-11.3.0-w64\mingw64\bin')
$ErrorActionPreference='Stop'
$env:PATH="$Bin;$env:PATH"
$dest=Join-Path $PSScriptRoot 'Standalone'
[IO.Directory]::CreateDirectory($dest) | Out-Null
foreach ($name in @('Replay.cpp','StudyView49.c','StudyView410.c')){
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot $name) -Destination $dest
}
Push-Location -LiteralPath $dest
try{
  foreach($id in @('49','410')){
    & "$Bin\gcc.exe" -O2 -Wall -Wextra -Werror -std=c11 -fno-fast-math -ffp-contract=off -shared -static-libgcc "StudyView$id.c" -o "StudyView$id.dll"
    if($LASTEXITCODE){throw 'DLL Build failed'}
  }
  & "$Bin\gcc.exe" -O2 -fno-fast-math -ffp-contract=off -Wall -Wextra -Werror -std=c++17 -static-libgcc -fno-rtti -fno-exceptions -s Replay.cpp -o Replay.exe -lws2_32 -lwinmm
  if($LASTEXITCODE){throw 'C++ Build failed'}
  Get-ChildItem -File|Where-Object {$_.Extension -in @('.exe','.dll')} | Get-FileHash
} finally{Pop-Location}