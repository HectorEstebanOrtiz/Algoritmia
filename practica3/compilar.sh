#!/bin/bash

# Autores: Ciro Fustero Zumeta (900506), Hector Esteban Ortiz (898030)
# Solo compila la practica (no ejecuta las pruebas). El ejecutable queda en ./p3
# y el analizador de resultados en build/analizador.

# Trabajamos siempre desde la carpeta del script
cd "$(dirname "$0")" || exit 1

# Si hay vcpkg (VCPKG_ROOT), usamos su OR-Tools; si no, el de ./ortools/linux
OPCIONES=()
if [ -n "$VCPKG_ROOT" ] && [ -f "$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" ]; then
    echo "Usando OR-Tools de vcpkg: $VCPKG_ROOT"
    OPCIONES+=("-DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake")
else
    # ortools/linux contiene el .tar.gz original de OR-Tools (se guarda comprimido
    # porque lleva enlaces simbolicos que Windows no sabe crear). La primera vez
    # se extrae en la propia carpeta ortools/linux.
    if [ ! -d ortools/linux/lib64/cmake/ortools ] && [ ! -d ortools/linux/lib/cmake/ortools ]; then
        archivo=$(ls ortools/linux/or-tools_*.tar.gz 2>/dev/null | head -n 1)
        if [ -z "$archivo" ]; then
            echo "Error: no se encuentra OR-Tools para Linux en ortools/linux"
            exit 1
        fi
        echo "Extrayendo $archivo ..."
        tar -xzf "$archivo" -C ortools/linux --strip-components=1 || { echo "Error al extraer OR-Tools"; exit 1; }
    fi
    echo "Usando OR-Tools de la carpeta ortools/linux"
fi

# OR-Tools para Linux esta compilado con un GCC moderno. Si el sistema tiene un
# gcc-toolset mas nuevo que el g++ por defecto (CentOS/RHEL 8), lo usamos.
if [ -z "$CXX" ]; then
    toolset=$(ls -d /opt/rh/gcc-toolset-*/root/usr/bin 2>/dev/null | sort -V | tail -n 1)
    if [ -n "$toolset" ] && [ -x "$toolset/g++" ]; then
        echo "Usando compilador de $toolset"
        export CC="$toolset/gcc" CXX="$toolset/g++"
    fi
fi

echo "Compilando el proyecto..."

# Limpiamos el build antiguo
rm -rf build

# Compilación del código con CMake (en modo Release)
cmake -B build -DCMAKE_BUILD_TYPE=Release "${OPCIONES[@]}" && cmake --build build -j

if [ $? -ne 0 ]; then
    echo "Error al compilar"
    exit 1
fi

# Compilamos el analizador aparte: si falla, el programa principal ya esta compilado
${CXX:-g++} -std=c++17 -O2 analizador_resultados.cpp -o build/analizador
if [ $? -ne 0 ]; then
    echo "Aviso: error al compilar el analizador (build/p3 si se ha compilado)"
fi

# Dejamos el ejecutable tambien en la carpeta de la practica con el nombre p3
cp build/p3 ./p3 || { echo "Error al copiar el ejecutable"; exit 1; }

echo "--- COMPILADO --- (ejecutable: ./p3)"
echo "Para ejecutarlo:"
echo "  ./p3 tests/01_triangulo.txt"
