// AUTORES: Ciro Fustero Zumeta (NIP: 900506) y Hector Esteban Ortiz (NIP: 898030)

// Algoritmo de pricing para la cobertura de vertices de peso minimo.
// Es un algoritmo 2-aproximado, ya que el beneficio que perdemos es como mucho el doble del optimo.

#include "Grafo.hpp"
#include "pricing.hpp"
#include <iostream>
using namespace std;

// Funcion que calcula con el metodo de pricing los encargos que hay que rechazar (cobertura de vertices) 
// y devuelve en pesoExcluidos la suma de sus beneficios originales
list<Vertice> pricing(grafo g, double& pesoExcluidos){
    list<Vertice> v;
    // Pesos originales: g se va modificando y en v quedan pesos residuales
    const vector<Vertice> original = g.vertices;
    pesoExcluidos = 0;
    // Recorremos las incompatibilidades una a una
    for (auto& arista : g.aristas) {
        // Si al origen le queda menos por pagar -> el precio es su peso restante,
        // el origen queda pagado y lo rechazamos
        if(g.vertices[arista.idx_origen].peso < g.vertices[arista.idx_destino].peso  && g.vertices[arista.idx_origen].peso != 0){
            g.vertices[arista.idx_destino].peso = g.vertices[arista.idx_destino].peso - g.vertices[arista.idx_origen].peso;
            v.push_back(g.vertices[arista.idx_origen]);
            pesoExcluidos += original[arista.idx_origen].peso;
            g.vertices[arista.idx_origen].peso = 0;
        // Si al destino le queda menos por pagar -> hacemos lo mismo con el destino
        }else if(g.vertices[arista.idx_origen].peso > g.vertices[arista.idx_destino].peso && g.vertices[arista.idx_destino].peso != 0){
            g.vertices[arista.idx_origen].peso = g.vertices[arista.idx_origen].peso - g.vertices[arista.idx_destino].peso;
            v.push_back(g.vertices[arista.idx_destino]);
            pesoExcluidos += original[arista.idx_destino].peso;
            g.vertices[arista.idx_destino].peso = 0;
        // Si a los dos les queda lo mismo -> los dos quedan pagados y rechazamos ambos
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
