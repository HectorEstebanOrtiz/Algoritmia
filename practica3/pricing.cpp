#include "Grafo.hpp"
#include "pricing.hpp"
#include <iostream>
using namespace std;

list<Vertice> pricing(grafo g, double& pesoExcluidos){
    list<Vertice> v;
    // Pesos originales: g se va modificando y en v quedan pesos residuales
    const vector<Vertice> original = g.vertices;
    pesoExcluidos = 0;
    for (auto& arista : g.aristas) {
        if(g.vertices[arista.idx_origen].peso < g.vertices[arista.idx_destino].peso  && g.vertices[arista.idx_origen].peso != 0){
            g.vertices[arista.idx_destino].peso = g.vertices[arista.idx_destino].peso - g.vertices[arista.idx_origen].peso;
            v.push_back(g.vertices[arista.idx_origen]);
            pesoExcluidos += original[arista.idx_origen].peso;
            g.vertices[arista.idx_origen].peso = 0;
        }else if(g.vertices[arista.idx_origen].peso > g.vertices[arista.idx_destino].peso && g.vertices[arista.idx_destino].peso != 0){
            g.vertices[arista.idx_origen].peso = g.vertices[arista.idx_origen].peso - g.vertices[arista.idx_destino].peso;
            v.push_back(g.vertices[arista.idx_destino]);
            pesoExcluidos += original[arista.idx_destino].peso;
            g.vertices[arista.idx_destino].peso = 0;
        }else if(g.vertices[arista.idx_origen].peso == g.vertices[arista.idx_destino].peso && g.vertices[arista.idx_origen].peso != 0){
            v.push_back(g.vertices[arista.idx_origen]);
            v.push_back(g.vertices[arista.idx_destino]);
            pesoExcluidos += original[arista.idx_origen].peso + original[arista.idx_destino].peso;
            g.vertices[arista.idx_origen].peso = 0;
            g.vertices[arista.idx_destino].peso = 0;
        }
    }
    return v;
}
