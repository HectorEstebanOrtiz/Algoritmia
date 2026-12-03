#pragma once
#include "Grafo.hpp"
#include <list>

// Resuelve la cobertura de vertices de peso minimo con programacion lineal
// entera (OR-Tools, SCIP). Devuelve en 'excluidos' los vertices elegidos y en
// 'pesoExcluidos' la suma de sus pesos.
void resolver(std::list<Vertice>& excluidos, double& pesoExcluidos, const grafo& g);
