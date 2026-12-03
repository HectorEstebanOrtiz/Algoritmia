#include "Grafo.hpp"
#include "lineal.hpp"
#include "pricing.hpp"
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

// Lee un fichero con el formato:
//   N M
//   b_1 ... b_N            (separados por tabulador, espacio o salto de línea)
//   u v                    (M líneas, una por incompatibilidad)
// Los encargos se numeran de 1 a N en el fichero; internamente se guardan
// en g.vertices con idx = id - 1, y las aristas usan esos índices.
bool leerGrafo(const string& fichero, grafo& g) {
    ifstream in(fichero);
    if (!in) {
        cerr << "Error: no se puede abrir el fichero '" << fichero << "'\n";
        return false;
    }

    int N, M;
    if (!(in >> N >> M)) {
        cerr << "Error: no se pudo leer N y M\n";
        return false;
    }
    if (N < 3 || N > 900) {
        cerr << "Aviso: N = " << N << " fuera del rango [3, 900]\n";
    }
    if (2 * M < N || 2LL * M > 1LL * N * (N - 1)) {
        cerr << "Aviso: M = " << M << " fuera del rango [N/2, N(N-1)/2]\n";
    }

    g.vertices.clear();
    g.aristas.clear();
    g.vertices.reserve(N);

    for (int i = 0; i < N; ++i) {
        double b;
        if (!(in >> b)) {
            cerr << "Error: faltan beneficios (leidos " << i << " de " << N << ")\n";
            return false;
        }
        g.vertices.push_back({i + 1, b});
    }

    vector<pair<int, int>> pares;
    pares.reserve(M);
    bool hayCero = false;
    for (int i = 0; i < M; ++i) {
        int u, v;
        if (!(in >> u >> v)) {
            cerr << "Error: faltan incompatibilidades (leidas " << i << " de " << M << ")\n";
            return false;
        }
        if (u == 0 || v == 0) hayCero = true;
        pares.push_back({u, v});
    }

    // Por defecto los encargos van de 1..N; si aparece un 0, se asume 0..N-1.
    const int desplazamiento = hayCero ? 0 : 1;
    for (auto [u, v] : pares) {
        int iu = u - desplazamiento, iv = v - desplazamiento;
        if (iu < 0 || iu >= N || iv < 0 || iv >= N) {
            cerr << "Error: incompatibilidad (" << u << ", " << v << ") fuera de rango\n";
            return false;
        }
        g.aristas.push_back({iu, iv});
    }
    return true;
}

// Muestra un conjunto de encargos excluidos (cobertura) y su resumen.
void mostrarResultado(const string& nombre, const list<Vertice>& excluidos,
                      double pesoExcluidos, double total, double ms) {
    cout << "=== " << nombre << " ===\n";
    cout << "Encargos excluidos (" << excluidos.size() << "):";
    for (const Vertice& v : excluidos) cout << " " << v.id;
    cout << "\n";
    cout << "Peso excluido:       " << pesoExcluidos << "\n";
    cout << "Beneficio obtenido:  " << total - pesoExcluidos << "\n";
    cout << "Tiempo de ejecucion: " << ms << " ms\n\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " <fichero_entrada>\n";
        return 1;
    }

    grafo g;
    if (!leerGrafo(argv[1], g)) return 1;

    double total = 0;
    for (const Vertice& v : g.vertices) total += v.peso;

    cout << "Encargos (N): " << g.vertices.size() << "\n";
    cout << "Incompatibilidades (M): " << g.aristas.size() << "\n";
    cout << "Beneficio total: " << total << "\n\n";

    using reloj = chrono::steady_clock;
    using ms = chrono::duration<double, milli>;

    // Pricing (aproximado)
    double pesoPricing = 0;
    auto t0 = reloj::now();
    list<Vertice> exclPricing = pricing(g, pesoPricing);
    auto t1 = reloj::now();
    mostrarResultado("Pricing", exclPricing, pesoPricing, total, ms(t1 - t0).count());

    // Programacion lineal entera (optimo)
    list<Vertice> exclLineal;
    double pesoLineal = 0;
    t0 = reloj::now();
    resolver(exclLineal, pesoLineal, g);
    t1 = reloj::now();
    mostrarResultado("Programacion lineal", exclLineal, pesoLineal, total, ms(t1 - t0).count());

    return 0;
}
