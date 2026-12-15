#pragma once

// AUTORES: Ciro Fustero Zumeta (NIP: 900506) y Hector Esteban Ortiz (NIP: 898030)
// Modulo del algoritmo de pricing

#include "Grafo.hpp"
#include <list>

// Funcion que calcula con el metodo de pricing los encargos que hay que rechazar (cobertura de vertices) 
// y devuelve en pesoExcluidos la suma de sus beneficios originales
std::list<Vertice> pricing(grafo g, double& pesoExcluidos);
