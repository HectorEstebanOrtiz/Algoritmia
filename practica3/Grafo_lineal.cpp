#include "Grafo_lineal.hpp"


Grafo_lineal::Grafo_lineal() = default;

void Grafo_lineal::agregarVertice(int id, int peso) {
    
    if (indicePorId.find(id) != indicePorId.end()) {
        return;
    }
    indicePorId[id] = vertices.size();
    vertices.push_back({id, peso, {}});
}

void Grafo_lineal::agregarArista(int id1, int id2) {
    auto it1 = indicePorId.find(id1);
    auto it2 = indicePorId.find(id2);

    if (it1 != indicePorId.end() && it2 != indicePorId.end()) {
        vertices[it1->second].adyacentes.push_back(id2);
        vertices[it2->second].adyacentes.push_back(id1);
    }
}

const vector<Vertice>& Grafo_lineal::obtenerVertices() const {
    return vertices;
}

const vector<pair<int, int>>& Grafo_lineal::obtenerAristas() const {
    vector<pair<int, int>> aristas;
    for (const auto& vertice : vertices) {
        for (int adyacenteId : vertice.adyacentes) {
            if (vertice.id < adyacenteId) { 
                aristas.emplace_back(vertice.id, adyacenteId);
            }
        }
    }
    return aristas;
}

const Vertice* Grafo_lineal::obtenerVerticePorId(int id) const {
    auto it = indicePorId.find(id);
    if (it != indicePorId.end()) {
        return &vertices[it->second];
    }
    return nullptr;
}