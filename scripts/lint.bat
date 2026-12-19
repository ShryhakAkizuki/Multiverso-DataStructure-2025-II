@echo off
rem =====================================================================
rem Lint estatico del proyecto con clang-tidy.
rem Requisitos:
rem   - clang-tidy en el PATH.
rem   - build/compile_commands.json.
rem Uso:
rem   scripts\lint.bat
rem =====================================================================
setlocal enabledelayedexpansion

set "ROOT=%~dp0.."
pushd "%ROOT%"

if not exist "build\compile_commands.json" (
    echo [lint] ERROR: falta build\compile_commands.json.
    echo [lint] Ejecuta primero:  cmake -S . -B build
    popd
    exit /b 2
)

where clang-tidy >nul 2>nul
if errorlevel 1 (
    echo [lint] ERROR: clang-tidy no esta en el PATH.
    echo [lint] Instala LLVM o agrega su carpeta bin al PATH.
    popd
    exit /b 2
)

set "WARN_FILE=%TEMP%\multiverso_lint_warnings.txt"

echo [lint] clang-tidy sobre src/ ^(config: .clang-tidy^)...

set "UNITS=src\core\Arcane.cpp src\core\Arrow.cpp src\graphics\Geometry.cpp src\graphics\Renderer.cpp src\graphics\ShaderManager.cpp src\ui\GUI.cpp src\utils\Camera.cpp src\main.cpp"

clang-tidy -p build %UNITS% --quiet 2>&1 | findstr /C:": warning:" > "%WARN_FILE%"
set "WARN_COUNT=0"
for /f %%c in ('find /c /v "" ^< "%WARN_FILE%"') do set "WARN_COUNT=%%c"

type "%WARN_FILE%"
del "%WARN_FILE%" >nul 2>nul

if "%WARN_COUNT%"=="0" (
    echo [lint] OK: 0 avisos en el codigo del proyecto.
    popd
    exit /b 0
) else (
    echo [lint] %WARN_COUNT% avisos de lint en el codigo del proyecto.
    popd
    exit /b 1
)

endlocal