#!/bin/bash

# Autores: Ciro Fustero Zumeta (900506), Hector Esteban Ortiz (898030)

echo "Compilando el proyecto..."

# Limpiamos el build antiguo
rm -rf build

# Compilación del código con CMake (en modo Release)
cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j

if [ $? -ne 0 ]; then
    echo "Error al compilar"
    exit 1
fi

# Añadimos las librerías dinámicas de OR-Tools (para entorno Linux/WSL)
export LD_LIBRARY_PATH="$(pwd)/ortools/lib:${LD_LIBRARY_PATH}"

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
    
    echo "Prueba con el fichero ${nombre_sin_ext} TERMINADA"
done

echo "--- TERMINADO ---"