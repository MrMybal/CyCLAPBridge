# SPDX-License-Identifier: MIT
[CmdletBinding()]
param(
    [string]$BuildDirectory = (Join-Path $PSScriptRoot 'build/windows-x64'),
    [string]$CMake = 'cmake',
    [string]$CyInstallerRoot = (Join-Path $PSScriptRoot '../CyInstaller'),
    [string]$CyInstaller,
    [string]$SigningKey = (Join-Path $env:LOCALAPPDATA 'CyInstaller/PublisherKeys/CyCLAPBridge/publisher.key'),
    [string]$Previous,
    [string]$ReleaseDirectory
)

$ErrorActionPreference = 'Stop'
$build = (Resolve-Path -LiteralPath $BuildDirectory).Path
$engineRoot = (Resolve-Path -LiteralPath $CyInstallerRoot).Path
if (!$CyInstaller) {
    $engineBuild = Join-Path $engineRoot 'build'
    $CyInstaller = Join-Path $engineBuild 'bin/Release/cyinstall.exe'
    $engineCache = Join-Path $engineBuild 'CMakeCache.txt'
    if (Test-Path -LiteralPath $engineCache -PathType Leaf) {
        $settings = Get-Content -Raw -LiteralPath $engineCache
        if ($settings -match '(?m)^CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE:[^=]+=(?<directory>[^\r\n]+)') {
            $CyInstaller = Join-Path $Matches.directory 'cyinstall.exe'
        }
    }
}
$engine = (Resolve-Path -LiteralPath $CyInstaller).Path
$engineVersion = & $engine --version
if ($LASTEXITCODE -ne 0 -or $engineVersion -notmatch '^\d+\.\d+\.\d+$' -or
    [version]$engineVersion -lt [version]'0.1.1') {
    throw 'Use CyInstaller 0.1.1 or newer with the same-build CLI and UI.'
}
$key = (Resolve-Path -LiteralPath $SigningKey).Path
if ($key.StartsWith($PSScriptRoot + [IO.Path]::DirectorySeparatorChar, [StringComparison]::OrdinalIgnoreCase)) {
    throw 'Keep the signing key outside the repository.'
}
if (!(Test-Path -LiteralPath (Join-Path (Split-Path $engine) 'cyinstall-ui.exe') -PathType Leaf)) {
    throw 'Place the corresponding cyinstall-ui.exe next to cyinstall.exe.'
}

$cache = Get-Content -Raw -LiteralPath (Join-Path $build 'CMakeCache.txt')
if ($cache -notmatch '(?m)^CMAKE_PROJECT_VERSION:STATIC=(\d+\.\d+\.\d+)\r?$') {
    throw 'Configure the Studio build before generating a release.'
}
$version = $Matches[1]
if ($cache -match '(?m)^CYCLAPBRIDGE_TEST_VERSION:STRING=[^\r\n]+') {
    throw 'Use the production application version for signed releases.'
}
if ($cache -notmatch '(?m)^CYCLAPBRIDGE_STATIC_RUNTIME:BOOL=ON\r?$' -or
    $cache -notmatch '(?m)^CMAKE_GENERATOR_PLATFORM:INTERNAL=x64\r?$') {
    throw 'Use the Windows x64 preset with the static MSVC runtime.'
}

$manifest = Join-Path $PSScriptRoot '.cyinstaller/cyinstaller.json'
& $engine manifest validate $manifest
if ($LASTEXITCODE -ne 0) { throw 'CyInstaller manifest validation failed.' }
$previousArgs = @()
if ($Previous) {
    $previousManifest = (Resolve-Path -LiteralPath $Previous).Path
    if (!(Test-Path -LiteralPath ($previousManifest + '.sig') -PathType Leaf)) {
        throw 'Provide the signature next to the previous update.json.'
    }
    $previousArgs = @('--previous', $previousManifest)
}
if (!$ReleaseDirectory) { $ReleaseDirectory = Join-Path $PSScriptRoot "dist/cyinstaller/v$version" }
$release = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($ReleaseDirectory)
if (Test-Path -LiteralPath $release) { throw "Release directory already exists: $release" }

& $CMake --build $build --config Release --parallel 6 --target CyCLAPBridgeStudio cyclapbridge-cli
if ($LASTEXITCODE -ne 0) { throw 'Studio build failed.' }
$work = Join-Path $build ('cyinstaller-' + [Guid]::NewGuid().ToString('N'))
$stage = Join-Path $work 'application'
& $CMake --install $build --config Release --component Studio --prefix $stage
if ($LASTEXITCODE -ne 0) { throw 'Studio staging failed.' }

$notices = Join-Path $stage 'Resources/licenses/studio/CyInstaller'
New-Item -ItemType Directory -Path $notices -Force | Out-Null
Copy-Item -LiteralPath (Join-Path $engineRoot 'LICENSE') -Destination $notices
Get-ChildItem -LiteralPath (Join-Path $engineRoot 'licenses') -File |
    Copy-Item -Destination $notices
$metadata = Join-Path $work 'metadata'
New-Item -ItemType Directory -Path $metadata | Out-Null
Copy-Item -LiteralPath $manifest, (Join-Path $PSScriptRoot 'LICENSE') -Destination $metadata

$argsForRelease = @(
    'release', '--manifest', (Join-Path $metadata 'cyinstaller.json'),
    '--changelog', (Join-Path $PSScriptRoot 'CHANGELOG.md'),
    '--app-dir', $stage, '--version', $version, '--platform', 'win-x64',
    '--out', $release, '--key', $key
) + $previousArgs
& $engine @argsForRelease
if ($LASTEXITCODE -ne 0) { throw 'CyInstaller release generation failed.' }
Write-Output (Join-Path $release "CyCLAPBridgeStudio-$version-win-x64-setup.exe")
