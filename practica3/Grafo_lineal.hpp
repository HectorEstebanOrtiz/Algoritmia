#pragma once
#include <unordered_map>
#include <vector>

using namespace std;


struct Vertice {
    int id, peso;
    vector<int> adyacentes;
};

class Grafo_lineal {

public:
    vector<Vertice> vertices;
    std::unordered_map<int, size_t> indicePorId;
    Grafo_lineal() = default;
    void agregarVertice(int id, int peso);
    void agregarArista(int id1, int id2);
    const vector<Vertice>& obtenerVertices() const;

    const vector<pair<int, int>>& obtenerAristas() const;
    const Vertice* obtenerVerticePorId(int id) const;
};
