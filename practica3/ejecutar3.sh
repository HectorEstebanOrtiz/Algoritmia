#!/bin/bash

# Autores: Ciro Fustero Zumeta (900506), Hector Esteban Ortiz (898030)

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

# Compilamos el analizador aparte: si falla, las pruebas se ejecutan
# igualmente pero sin generar la tabla de resultados
tabla=1
${CXX:-g++} -std=c++17 -O2 analizador_resultados.cpp -o build/analizador
if [ $? -ne 0 ]; then
    echo "Aviso: error al compilar el analizador, no se generara tablaResultados.txt"
    tabla=0
fi

# Añadimos las librerías dinámicas de OR-Tools (para entorno Linux/WSL)
export LD_LIBRARY_PATH="$(pwd)/ortools/linux/lib64:$(pwd)/ortools/linux/lib:${LD_LIBRARY_PATH}"

# Creamos el directorio de las pruebas automáticas
mkdir -p resultadoPruebasAuto

rm -f tablaResultados.txt
touch tablaResultados.txt

cabecera=1

# Aplicamos las pruebas a todos los txt que se encuentren en el directorio de test
for dict in tests/*.txt; do
    # Evita fallo si la carpeta tests está vacía
    [ -e "$dict" ] || continue

    nombre_archivo=$(basename "$dict")
    nombre_sin_ext="${nombre_archivo%.*}"
    
    nombre_resultado="resultadoPruebasAuto/${nombre_sin_ext}_resultado.txt"
    rm -f "${nombre_resultado}"
    
    echo "Procesando prueba con el fichero ${nombre_sin_ext}"
    
    # Ejecutamos el binario generado dentro de build
    ./build/p3 "$dict" > "${nombre_resultado}"

    # Añadimos la fila de esta prueba a la tabla (la primera vez con cabecera)
    if [ "$tabla" -eq 1 ]; then
        if [ "$cabecera" -eq 1 ]; then
            ./build/analizador "${nombre_resultado}" >> tablaResultados.txt
            cabecera=0
        else
            ./build/analizador "${nombre_resultado}" 0 >> tablaResultados.txt
        fi
    fi

    echo "Prueba con el fichero ${nombre_sin_ext} TERMINADA"
done

echo "--- TERMINADO --- (tabla comparativa en tablaResultados.txt)"