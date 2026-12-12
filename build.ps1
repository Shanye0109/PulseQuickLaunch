[CmdletBinding()]
param(
    [string]$SdkRoot = (Join-Path $PSScriptRoot "_sdk"),
    [switch]$SkipSmokeTest
)
$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

function Invoke-PythonCli {
    param([string[]]$Arguments, [string]$FailureMessage)
    & python @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$FailureMessage (exit code $LASTEXITCODE)" }
}

if (!(Test-Path $SdkRoot)) { throw "SDK root not found: $SdkRoot" }
$SdkRoot = (Resolve-Path $SdkRoot).Path
$Cli = Join-Path $SdkRoot "tools\extensions\pulse_ext.py"
if (!(Test-Path $Cli)) { throw "pulse_ext.py not found under $SdkRoot" }
if (!(Get-Command python -ErrorAction SilentlyContinue)) { throw "Python 3 is required." }

$manifest = Join-Path $PSScriptRoot "manifest.json"
if (!(Test-Path $manifest)) { throw "manifest.json is missing." }
try { $null = Get-Content -Raw -LiteralPath $manifest | ConvertFrom-Json }
catch { throw "manifest.json is invalid JSON: $_" }

Invoke-PythonCli @($Cli, "--offline", "--json", "build", $PSScriptRoot, "--config", "Release", "--sdk-root", $SdkRoot) "Native build failed"

if (!$SkipSmokeTest) {
    Invoke-PythonCli @($Cli, "--offline", "--json", "test", $PSScriptRoot, "--smoke-commands", "--strict-resources") "SDK smoke test failed"
}

$buildDir = Join-Path $PSScriptRoot "build"
$dll = Join-Path $buildDir "com_shanye_quicklaunch.dll"
if (!(Test-Path $dll)) { throw "Expected DLL not found: $dll" }
$staged = Join-Path $buildDir "manifest.json"
$dist = Join-Path $PSScriptRoot "dist"
New-Item -ItemType Directory -Force $dist | Out-Null
$package = Join-Path $dist "com.shanye.quicklaunch.pulse-ext"

Invoke-PythonCli @($Cli, "--offline", "--json", "native-manifest", $manifest, "--library", $dll, "--output", $staged) "Manifest staging failed"
Invoke-PythonCli @($Cli, "--offline", "--json", "pack", $staged, "--output", $package) "Package creation failed"
Invoke-PythonCli @($Cli, "--offline", "--json", "verify", $package) "Package verification failed"
Write-Host "Created and verified: $package" -ForegroundColor Green
