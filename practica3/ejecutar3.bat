@echo off
setlocal enabledelayedexpansion

REM Autores: Ciro Fustero Zumeta (900506), Hector Esteban Ortiz (898030)

REM Trabajamos siempre desde la carpeta del script (aunque se lance desde otro sitio)
cd /d "%~dp0"

REM Comprobamos que CMake esta instalado
where cmake >nul 2>nul
if errorlevel 1 (
    echo Error: no se encuentra CMake. Instalalo y anadelo al PATH.
    exit /b 1
)

REM Buscamos OR-Tools:
REM   1. vcpkg indicado en la variable de entorno VCPKG_ROOT
REM   2. vcpkg en C:\vcpkg
REM   3. OR-Tools descomprimido en la carpeta .\ortools
set "TOOLCHAIN="
if defined VCPKG_ROOT (
    if exist "%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" set "TOOLCHAIN=%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake"
)
if not defined TOOLCHAIN (
    if exist "C:\vcpkg\scripts\buildsystems\vcpkg.cmake" set "TOOLCHAIN=C:\vcpkg\scripts\buildsystems\vcpkg.cmake"
)

set "OPCIONES="
if defined TOOLCHAIN (
    echo Usando OR-Tools de vcpkg: !TOOLCHAIN!
    set OPCIONES="-DCMAKE_TOOLCHAIN_FILE=!TOOLCHAIN!"
) else if exist "ortools\windows\lib\cmake\ortools" (
    echo Usando OR-Tools de la carpeta ortools\windows
) else (
    echo Error: no se encuentra OR-Tools.
    echo   - Instalalo con vcpkg ^(vcpkg install ortools^) y define VCPKG_ROOT, o
    echo   - descarga OR-Tools para Windows ^(Visual Studio^) y descomprimelo en ortools\windows
    exit /b 1
)

echo Compilando el proyecto...

REM Limpiamos el build antiguo 
if exist build rmdir /s /q build

REM Configuracion con CMake para usar el Visual Studio / Build Tools mas reciente instalado
cmake -S . -B build %OPCIONES%
if errorlevel 1 (
    echo Error al configurar CMake. Necesitas Visual Studio o Build Tools con "Desarrollo para el escritorio con C++".
    exit /b 1
)

REM Compilacion en modo Release
cmake --build build --config Release
if errorlevel 1 (
    echo Error al compilar
    exit /b 1
)

REM El ejecutable esta en build\Release con Visual Studio, o en build con otros generadores
set "EXE=build\Release\p3.exe"
if not exist "%EXE%" set "EXE=build\p3.exe"
if not exist "%EXE%" (
    echo Error: no se encuentra el ejecutable p3.exe
    exit /b 1
)
REM Compilamos el analizador aparte con g++: si falla, las pruebas se ejecutan
REM igualmente pero sin generar la tabla de resultados
set "ANALIZADOR=build\analizador.exe"
set TABLA=0
where g++ >nul 2>nul
if errorlevel 1 (
    echo Aviso: no se encuentra g++, no se generara tablaResultados.txt
) else (
    g++ -std=c++17 -O2 -static analizador_resultados.cpp -o "%ANALIZADOR%"
    if errorlevel 1 (
        echo Aviso: error al compilar el analizador, no se generara tablaResultados.txt
    ) else (
        set TABLA=1
    )
)

REM Si OR-Tools trae DLLs, las anadimos al PATH de esta sesion
if exist "ortools\windows\bin" set "PATH=%CD%\ortools\windows\bin;%PATH%"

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

    "!EXE!" "%%f" > "!nombre_resultado!"

    REM Anadimos la fila de esta prueba a la tabla (la primera vez con cabecera)
    if "!TABLA!"=="1" (
        if "!cabecera!"=="1" (
            "!ANALIZADOR!" "!nombre_resultado!" >> tablaResultados.txt
            set cabecera=0
        ) else (
            "!ANALIZADOR!" "!nombre_resultado!" 0 >> tablaResultados.txt
        )
    )

    echo Prueba con el fichero !nombre_sin_ext! TERMINADA
)

echo --- TERMINADO --- (tabla comparativa en tablaResultados.txt)
endlocal
