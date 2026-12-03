#pragma once
#include "Grafo.hpp"
#include <list>

// Devuelve los vertices elegidos por el metodo de pricing para la cobertura
// y en 'pesoExcluidos' la suma de sus pesos originales.
// Recibe el grafo por copia, asi que el original no se modifica.
std::list<Vertice> pricing(grafo g, double& pesoExcluidos);
