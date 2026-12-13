@echo off
setlocal enabledelayedexpansion

REM Autores: Ciro Fustero Zumeta (900506), Hector Esteban Ortiz (898030)

echo Compilando el proyecto...

REM Limpiamos el build antiguo
if exist build rmdir /s /q build

REM Compilacion del codigo con CMake en modo Release
cmake -B build -DCMAKE_TOOLCHAIN_FILE="C:\vcpkg\scripts\buildsystems\vcpkg.cmake"
if %errorlevel% neq 0 (
    echo Error al configurar CMake
    exit /b 1
)

cmake --build build --config Release
if %errorlevel% neq 0 (
    echo Error al compilar
    exit /b 1
)

REM Añadimos las DLLs de OR-Tools al PATH de esta sesion
set "PATH=%CD%\ortools\bin;%PATH%"

REM Creamos el directorio de las pruebas automaticas
if not exist resultadoPruebasAuto mkdir resultadoPruebasAuto

if exist tablaResultados.txt del /f /q tablaResultados.txt
type nul > tablaResultados.txt

set cabecera=1

REM Aplicamos las pruebas a todos los txt que se encuentren en el directorio tests
for %%f in (tests\*.txt) do (
    set "nombre_sin_ext=%%~nf"
    set "nombre_resultado=resultadoPruebasAuto\!nombre_sin_ext!_resultado.txt"

    if exist "!nombre_resultado!" del /f /q "!nombre_resultado!"

    echo Procesando prueba con el fichero !nombre_sin_ext!

    build\Release\p3.exe "%%f" > "!nombre_resultado!"

    echo Prueba con el fichero !nombre_sin_ext! TERMINADA
)

echo --- TERMINADO ---
endlocal