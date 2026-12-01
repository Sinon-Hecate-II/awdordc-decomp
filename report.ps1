
# Advance Wars: Days of Ruin - Report Generator
cd "C:\Users\Techo\Downloads\awdordc-decomp"

$ErrorActionPreference = "Stop"

$configPath = Join-Path (Get-Location) "objdiff.json"
$backupPath = "$configPath.report-backup"
$reportPath = "build\yw2e\report.json"

# Check required files
if (-not (Test-Path $configPath)) {
    throw "objdiff.json not found."
}

if (-not (Test-Path ".\objdiff-cli1.exe")) {
    throw "objdiff-cli1.exe not found."
}

if (Test-Path $backupPath) {
    throw "An existing report backup was found. Check it before continuing: $backupPath"
}

# Back up the original configuration
Copy-Item $configPath $backupPath

try {
    Write-Host "Preparing objdiff configuration..." -ForegroundColor Cyan

    $config = Get-Content $configPath -Raw | ConvertFrom-Json

    # Four objects that previously failed compilation
    $missing = @(
    )

    foreach ($unit in $config.units) {
        foreach ($name in $missing) {
            if ($unit.name -like "*/$name") {
                $unit.PSObject.Properties.Remove("base_path")
                Write-Host "Skipping missing object: $name"
            }
        }
    }

    # Save JSON without UTF-8 BOM
    $json = $config | ConvertTo-Json -Depth 100

    [System.IO.File]::WriteAllText(
        $configPath,
        $json,
        (New-Object System.Text.UTF8Encoding($false))
    )

    # Generate report
    New-Item -ItemType Directory -Force "build\yw2e" | Out-Null

    Write-Host "Generating objdiff report..." -ForegroundColor Cyan

    .\objdiff-cli1.exe report generate -o $reportPath

    if ($LASTEXITCODE -ne 0) {
        throw "Report generation failed (exit code $LASTEXITCODE)."
    }

    if (-not (Test-Path $reportPath)) {
        throw "Report file was not created."
    }

    Write-Host "Report generated successfully!" -ForegroundColor Green
    Write-Host "Location: $reportPath"
}
finally {
    # Always restore the original configuration
    Copy-Item $backupPath $configPath -Force
    Remove-Item $backupPath -Force

    Write-Host "Original objdiff.json restored." -ForegroundColor Yellow
}

