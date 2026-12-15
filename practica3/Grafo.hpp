// AUTORES: Ciro Fustero Zumeta (NIP: 900506) y Hector Esteban Ortiz (NIP: 898030)

// Estructura del grafo de encargos que usan los dos algoritmos. Cada vertice
// es un encargo y cada arista una incompatibilidad entre dos encargos.

#pragma once
#include <list>
#include <vector>
using namespace std;

// Encargo: su identificador (de 1 a N) y su beneficio (el peso del vertice)
struct Vertice {
    int id;
    double peso;
};

// Incompatibilidad: posiciones en el vector de vertices de los dos encargos
// que no se pueden hacer a la vez
struct Arista {
    int idx_origen, idx_destino;
};

// Grafo: guardamos los vertices en un vector (para acceder por posicion) y
// las aristas en una lista (solo las recorremos)
struct grafo {
    vector<Vertice> vertices;
    list<Arista> aristas;
};
