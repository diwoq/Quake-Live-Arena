param(
    [ValidateSet("x64", "ARM64")][string]$Platform = "x64",
    [string]$Toolset = "v145"
)

$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$archive = Join-Path $root "misc\msvc\pgo\$Platform.zip"
$drive = "Q:"
$common = @("/p:Configuration=Release", "/p:Platform=$Platform", "/p:PlatformToolset=$Toolset", "/m", "/nologo")

function Get-CompilerVersion {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
    $install = & $vswhere -latest -products * -property installationPath
    foreach ($name in "Microsoft.VCToolsVersion.$Toolset.default.txt", "Microsoft.VCToolsVersion.default.txt") {
        $file = Join-Path $install "VC\Auxiliary\Build\$name"
        if (Test-Path $file) { return (Get-Content $file -Raw).Trim() }
    }
    return ""
}

function Build-WithProfile {
    if (-not (Test-Path $archive)) {
        Write-Host "No compiler profile for $Platform."
        return $false
    }
    $folder = Join-Path $root "build\pgo"
    if (Test-Path $folder) { Remove-Item $folder -Recurse -Force }
    Expand-Archive $archive $folder
    $wanted = (Get-Content (Join-Path $folder "compiler.txt") -Raw).Trim()
    $have = Get-CompilerVersion
    if ($wanted -ne $have) {
        Write-Host "::warning::The compiler profile is for $wanted and this machine has $have."
        return $false
    }
    if (Test-Path "$drive\") {
        Write-Host "::warning::$drive is in use, the compiler profile can't be used."
        return $false
    }
    & subst.exe $drive $root
    Push-Location "$drive\"
    try {
        & msbuild "misc\msvc\quakezero.sln" @common "/p:QZProfile=/USEPROFILE" "/p:QZProfileDir=$drive\build\pgo" | Out-Host
        $built = $LASTEXITCODE -eq 0
    } finally {
        Pop-Location
        & subst.exe $drive /D
    }
    if (-not $built) { Write-Host "::warning::The build with the compiler profile failed." }
    return $built
}

if (Build-WithProfile) {
    Write-Host "Built with the compiler profile."
    exit 0
}

Write-Host "Building without a compiler profile."
$output = Join-Path $root "build\Release"
if (Test-Path $output) { Remove-Item $output -Recurse -Force }
Push-Location $root
try {
    & msbuild "misc\msvc\quakezero.sln" @common | Out-Host
    exit $LASTEXITCODE
} finally {
    Pop-Location
}
