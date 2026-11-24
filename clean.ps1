$targets = @(Get-Item (Join-Path $PSScriptRoot "build") -ErrorAction SilentlyContinue) +
           @(Get-ChildItem $PSScriptRoot -Directory -Filter "cmake-build-*")

foreach ($dir in $targets) {
    try {
        Remove-Item -Recurse -Force $dir.FullName -ErrorAction Stop
        Write-Host "Removed $($dir.Name)"
    } catch {
        Write-Warning "Could not remove $($dir.Name): $($_.Exception.Message)"
    }
}

if ($targets.Count -eq 0) { Write-Host "Nothing to clean" }