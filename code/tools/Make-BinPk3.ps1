param(
    [Parameter(Position=0)]
    [string]$TargetDir
)

$TargetDir = $TargetDir.Trim('"').TrimEnd('\')

if ($TargetDir -match '(?i)(.*baseqz[\\/]qla)') {
    $moduleDir = $Matches[1]
} else {
    $moduleDir = Join-Path $TargetDir "baseqz\qla"
}

if (-not (Test-Path $moduleDir)) {
    Write-Warning "moduleDir directory not found: $moduleDir"
    exit 0
}

$mutex = New-Object System.Threading.Mutex($false, "Global\IobinPk3Build")
$mutex.WaitOne() | Out-Null
try {
    Push-Location $moduleDir

    $dlls = Get-ChildItem -Filter "*.dll" -File
    if ($dlls.Count -eq 0) {
        Write-Host "No DLLs found in $moduleDir; skipping iobin pk3 creation"
        Pop-Location
        exit 0
    }

    $pk3Name = "iobin.pk3"
    $zipName = "iobin.zip"

    if (Test-Path $pk3Name) { Remove-Item $pk3Name -Force }
    if (Test-Path $zipName) { Remove-Item $zipName -Force }

    Compress-Archive -Path $dlls.FullName -DestinationPath $zipName
    Rename-Item $zipName $pk3Name -Force

    Write-Host "$pk3Name created with $($dlls.Count) DLL(s)"

    Pop-Location
} finally {
    $mutex.ReleaseMutex()
}
