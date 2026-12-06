<#
.SYNOPSIS
  Copies the DLSSToggle plugin into an Unreal project and, optionally, builds it.

.EXAMPLE
  .\Install-DLSSToggle.ps1 -Project "D:\Games\MyGame\MyGame.uproject"
  .\Install-DLSSToggle.ps1 -Project "D:\Games\MyGame\MyGame.uproject" -EngineDir "C:\Program Files\Epic Games\UE_5.7" -Build
#>
param(
    [Parameter(Mandatory = $true)][string]$Project,
    [string]$EngineDir,
    [switch]$Build
)

$ErrorActionPreference = 'Stop'

if (-not (Test-Path $Project) -or [IO.Path]::GetExtension($Project) -ne '.uproject') {
    throw "Not a .uproject file: $Project"
}

$source = Join-Path $PSScriptRoot 'Plugins\DLSSToggle'
$projectDir = Split-Path $Project -Parent
$target = Join-Path $projectDir 'Plugins\DLSSToggle'

if (Test-Path $target) {
    Write-Host "Updating existing plugin at $target"
    Remove-Item -Recurse -Force $target
}
New-Item -ItemType Directory -Force (Split-Path $target -Parent) | Out-Null
Copy-Item -Recurse $source $target
Write-Host "Copied DLSSToggle to $target"

# Enable it in the .uproject (keeps everything else as-is).
$json = Get-Content $Project -Raw | ConvertFrom-Json
if (-not $json.PSObject.Properties['Plugins']) {
    $json | Add-Member -NotePropertyName Plugins -NotePropertyValue @()
}
if (-not ($json.Plugins | Where-Object { $_.Name -eq 'DLSSToggle' })) {
    $json.Plugins = @($json.Plugins) + [pscustomobject]@{ Name = 'DLSSToggle'; Enabled = $true }
    $json | ConvertTo-Json -Depth 20 | Set-Content -Encoding utf8 $Project
    Write-Host "Enabled DLSSToggle in $(Split-Path $Project -Leaf)"
}

if ($Build) {
    if (-not $EngineDir) { throw "-Build needs -EngineDir (e.g. C:\Program Files\Epic Games\UE_5.7)" }
    $ubt = Join-Path $EngineDir 'Engine\Build\BatchFiles\Build.bat'
    $name = [IO.Path]::GetFileNameWithoutExtension($Project)
    & $ubt "${name}Editor" Win64 Development "-Project=$Project" -WaitMutex
    if ($LASTEXITCODE -ne 0) { throw "Build failed ($LASTEXITCODE)" }
}

Write-Host "Done. Open the project: the 'DLSS 5: ON/OFF' button is on the level editor toolbar (Ctrl+Shift+F8)."
