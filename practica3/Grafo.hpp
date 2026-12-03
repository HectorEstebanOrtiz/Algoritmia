#pragma once
#include <list>
#include <vector>
using namespace std;

struct Vertice {
    int id;
    double peso;
};

struct Arista {
    int idx_origen, idx_destino;
};

struct grafo {
    vector<Vertice> vertices;
    list<Arista> aristas;
};