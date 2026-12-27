$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    Write-Host 'Установите CMake и компилятор C++ (Visual Studio Build Tools с компонентом «Разработка классических приложений на C++»).'
    Read-Host 'Нажмите Enter'
    exit 1
}
cmake -S . -B build
if ($LASTEXITCODE -ne 0) { throw 'Ошибка конфигурации CMake' }
cmake --build build --config Release
if ($LASTEXITCODE -ne 0) { throw 'Ошибка сборки' }
$exe = @('build/Release/rest_server.exe','build/rest_server.exe') | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $exe) { throw 'Не найден rest_server.exe' }
Write-Host 'После запуска откройте frontend/index.html. Для входа используйте user1 / user1.'
& (Resolve-Path $exe).Path
