param(
    [string]$SdkRoot = (Join-Path $PSScriptRoot "_sdk"),
    [switch]$SkipSmokeTest
)
$ErrorActionPreference = "Stop"
$SdkRoot = (Resolve-Path $SdkRoot).Path
$Cli = Join-Path $SdkRoot "tools\extensions\pulse_ext.py"
if (!(Test-Path $Cli)) { throw "pulse_ext.py not found under $SdkRoot" }

python $Cli --offline --json build $PSScriptRoot --config Release --sdk-root $SdkRoot
if ($LASTEXITCODE -ne 0) { throw "Native build failed: $LASTEXITCODE" }
if (!$SkipSmokeTest) {
    python $Cli --offline --json test $PSScriptRoot --smoke-commands --strict-resources
    if ($LASTEXITCODE -ne 0) { throw "SDK smoke test failed: $LASTEXITCODE" }
}
$buildDir = Join-Path $PSScriptRoot "build"
$dll = Join-Path $buildDir "com_shanye_quicklaunch.dll"
$staged = Join-Path $buildDir "manifest.json"
$dist = Join-Path $PSScriptRoot "dist"
New-Item -ItemType Directory -Force $dist | Out-Null
$package = Join-Path $dist "com.shanye.quicklaunch.pulse-ext"
python $Cli --offline --json native-manifest (Join-Path $PSScriptRoot "manifest.json") --library $dll --output $staged
if ($LASTEXITCODE -ne 0) { throw "Manifest staging failed: $LASTEXITCODE" }
python $Cli --offline --json pack $staged --output $package
if ($LASTEXITCODE -ne 0) { throw "Package creation failed: $LASTEXITCODE" }
python $Cli --offline --json verify $package
if ($LASTEXITCODE -ne 0) { throw "Package verification failed: $LASTEXITCODE" }
Write-Host "Created: $package" -ForegroundColor Green
