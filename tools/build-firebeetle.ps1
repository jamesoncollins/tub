param([switch]$Reconfigure)
$ErrorActionPreference = 'Stop'
Push-Location (Split-Path -Parent $PSScriptRoot)
try {
    # Prefer an activated ESP-IDF shell. Also support the local Windows SDK cache.
    if (-not $env:IDF_PATH) {
        $env:IDF_PATH = "$PWD\build\esp\esp-idf-v5.5.3"
        $env:IDF_TOOLS_PATH = "$PWD\build\esp\tools"
        $env:IDF_PYTHON_ENV_PATH = "$env:IDF_TOOLS_PATH\python_env\idf5.5_py3.11_env"
        if (-not (Test-Path "$env:IDF_PYTHON_ENV_PATH\Scripts\python.exe")) {
            throw 'Open VS Code from an activated ESP-IDF 5.5.3 shell.'
        }
        $bins = (Get-ChildItem "$env:IDF_TOOLS_PATH\tools\*\*\*\bin" -Directory).FullName
        $env:PATH = "$PWD\build\rv\bin;$env:IDF_PYTHON_ENV_PATH\Scripts;" + ($bins -join ';') + ";$env:PATH"
        $env:IDF_COMPONENT_MANAGER = '0'
        $env:ESP_IDF_VERSION = '5.5'
        $env:IDF_CCACHE_ENABLE = '0'
        $env:IDF_TOOLCHAIN = 'gcc'
    }
    $project = 'devices/ble-sensor-node/firmware/tub-sensor-hub'
    $build = "$PWD\build\ble-fb"
    $action = if ($Reconfigure) { 'reconfigure' } else { 'build' }
    python "$env:IDF_PATH\tools\idf.py" -C $project -B $build -DHUB_BOARD=firebeetle $action
    if ($LASTEXITCODE) { exit $LASTEXITCODE }
    if (-not $Reconfigure) {
        Set-Location $build
        python -m esptool --chip esp32c6 merge_bin -o hub_firebeetle_full.bin '@flash_args'
        if ($LASTEXITCODE) { exit $LASTEXITCODE }
    }
} finally {
    Pop-Location
}
