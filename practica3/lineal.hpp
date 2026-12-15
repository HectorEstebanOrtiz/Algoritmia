#pragma once

// AUTORES: Ciro Fustero Zumeta (NIP: 900506) y Hector Esteban Ortiz (NIP: 898030)
// Modulo del algoritmo lineal

#include "Grafo.hpp"
#include <list>

//Funcion que calcula los encargos que hay que rechazar resolviendo la
//relajacion lineal del problema y redondeando su solucion
//excluidos son los encargos rechazados y pesoExcluidos la suma de los beneficios de dichos encargps
void resolver(std::list<Vertice>& excluidos, double& pesoExcluidos, const grafo& g);
