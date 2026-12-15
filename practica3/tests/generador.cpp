// AUTORES: Ciro Fustero Zumeta (NIP: 900506) y Hector Esteban Ortiz (NIP: 898030)
//
// Generador de casos de prueba para la practica 3. Con este programa hemos
// generado todos los ficheros de la carpeta tests.
// Uso: generador <carpeta_salida>
//
// Formato de cada fichero:
//   N M
//   b_1 <tab> ... <tab> b_N
//   u v            (M lineas, encargos numerados de 1 a N)
// Restricciones: 3 <= N <= 900, N/2 <= M <= N(N-1)/2, sin aristas repetidas
// ni bucles. La semilla es fija para que los ficheros sean reproducibles.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using Aristas = vector<pair<int, int>>;  // indices 0..N-1

static mt19937 rng(20261203);
static string carpeta;
static int generados = 0;

// ---------------------------------------------------------------- pesos
// Funcion que devuelve n pesos iguales a w.
vector<double> pesosIguales(int n, double w = 1.0) { return vector<double>(n, w); }

// Funcion que devuelve n pesos reales aleatorios entre lo y hi, redondeados
// a dos decimales.
vector<double> pesosUniformes(int n, double lo, double hi) {
    uniform_real_distribution<double> d(lo, hi);
    vector<double> w(n);
    for (double& x : w) x = round(d(rng) * 100) / 100;
    return w;
}

// Funcion que devuelve n pesos enteros aleatorios entre lo y hi.
vector<double> pesosEnteros(int n, int lo, int hi) {
    uniform_int_distribution<int> d(lo, hi);
    vector<double> w(n);
    for (double& x : w) x = d(rng);
    return w;
}

// Funcion que devuelve n pesos aleatorios entre lo y hi con distribucion
// log-uniforme, para tener pesos de ordenes de magnitud muy distintos.
vector<double> pesosDispares(int n, double lo, double hi) {
    uniform_real_distribution<double> d(log(lo), log(hi));
    vector<double> w(n);
    for (double& x : w) x = round(exp(d(rng)) * 100) / 100;
    return w;
}

// ---------------------------------------------------------------- grafos
// Funcion que devuelve m aristas aleatorias distintas entre n vertices.
Aristas aleatorio(int n, long long m) {
    long long maxM = 1LL * n * (n - 1) / 2;
    Aristas a;
    if (m * 2 > maxM) {  // denso: enumeramos todas y nos quedamos con m
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) a.push_back({i, j});
        shuffle(a.begin(), a.end(), rng);
        a.resize(m);
    } else {  // disperso: sacamos aristas al azar y descartamos las repetidas
        set<pair<int, int>> vistos;
        uniform_int_distribution<int> d(0, n - 1);
        while ((long long)a.size() < m) {
            int u = d(rng), v = d(rng);
            if (u == v) continue;
            if (u > v) swap(u, v);
            if (vistos.insert({u, v}).second) a.push_back({u, v});
        }
    }
    return a;
}

// Funcion que devuelve todas las aristas posibles entre n vertices
// (barajadas, porque usamos aleatorio).
Aristas completo(int n) { return aleatorio(n, 1LL * n * (n - 1) / 2); }

// Funcion que devuelve las aristas de un camino 0-1-2-...-(n-1).
Aristas camino(int n) {
    Aristas a;
    for (int i = 0; i + 1 < n; ++i) a.push_back({i, i + 1});
    return a;
}

// Funcion que devuelve las aristas de un ciclo de n vertices.
Aristas ciclo(int n) {
    Aristas a = camino(n);
    a.push_back({n - 1, 0});
    return a;
}

// Funcion que devuelve las aristas de una estrella de n vertices.
// Centro = vertice 0
Aristas estrella(int n) {
    Aristas a;
    for (int i = 1; i < n; ++i) a.push_back({0, i});
    return a;
}

// Funcion que devuelve las aristas de un grafo bipartito completo.
// Lado A = 0..a-1, lado B = a..a+b-1
Aristas bipartitoCompleto(int a, int b) {
    Aristas r;
    for (int i = 0; i < a; ++i)
        for (int j = 0; j < b; ++j) r.push_back({i, a + j});
    return r;
}

// Funcion que devuelve las aristas de un emparejamiento perfecto.
// Parejas (0,1), (2,3), ...  -> M = N/2
Aristas emparejamiento(int n) {
    Aristas a;
    for (int i = 0; i + 1 < n; i += 2) a.push_back({i, i + 1});
    return a;
}

// Funcion que devuelve las aristas de una rejilla de filas x cols vertices,
// uniendo cada vertice con el de su derecha y el de debajo.
Aristas rejilla(int filas, int cols) {
    Aristas a;
    for (int f = 0; f < filas; ++f)
        for (int c = 0; c < cols; ++c) {
            int id = f * cols + c;
            if (c + 1 < cols) a.push_back({id, id + 1});
            if (f + 1 < filas) a.push_back({id, id + cols});
        }
    return a;
}

// Funcion que devuelve las aristas de un arbol aleatorio de n vertices: cada
// vertice i se une con uno anterior elegido al azar.
Aristas arbolAleatorio(int n) {
    Aristas a;
    for (int i = 1; i < n; ++i) a.push_back({uniform_int_distribution<int>(0, i - 1)(rng), i});
    return a;
}

// Funcion que devuelve las aristas de k triangulos disjuntos (N = 3k, M = 3k).
Aristas triangulos(int k) {
    Aristas a;
    for (int t = 0; t < k; ++t) {
        int b = 3 * t;
        a.push_back({b, b + 1});
        a.push_back({b + 1, b + 2});
        a.push_back({b, b + 2});
    }
    return a;
}

// ---------------------------------------------------------------- salida
// Funcion que escribe en la carpeta de salida el fichero nombre.txt con los
// pesos w y las aristas a en el formato de entrada de la practica. Si barajar
// es true, cambiamos el orden de las aristas al azar. Avisamos si el caso no
// cumple las restricciones del enunciado.
void escribir(const string& nombre, const vector<double>& w, Aristas a, bool barajar = true) {
    int n = (int)w.size();
    long long m = (long long)a.size();
    if (n < 3 || n > 900 || 2 * m < n || m > 1LL * n * (n - 1) / 2) {
        fprintf(stderr, "AVISO: %s no cumple las restricciones (N=%d, M=%lld)\n", nombre.c_str(), n, m);
    }
    if (barajar) shuffle(a.begin(), a.end(), rng);

    string ruta = carpeta + "/" + nombre + ".txt";
    FILE* f = fopen(ruta.c_str(), "w");
    if (!f) {
        fprintf(stderr, "No se puede crear %s\n", ruta.c_str());
        return;
    }
    fprintf(f, "%d %lld\n", n, m);
    for (int i = 0; i < n; ++i) fprintf(f, "%g%c", w[i], i + 1 < n ? '\t' : '\n');
    for (auto [u, v] : a) {
        if (rng() & 1) swap(u, v);  // orientacion aleatoria
        fprintf(f, "%d %d\n", u + 1, v + 1);
    }
    fclose(f);
    printf("%-40s N=%-4d M=%lld\n", nombre.c_str(), n, m);
    ++generados;
}

// Funcion principal: genera todos los casos de prueba en la carpeta que recibe
// como argumento (o en la actual si no recibe ninguna).
int main(int argc, char* argv[]) {
    carpeta = argc > 1 ? argv[1] : ".";

    // ---- 1. Casos pequenos y estructurados (se puede comprobar a mano)
    escribir("01_triangulo", {1, 2, 3}, completo(3), false);
    escribir("02_camino_10", pesosUniformes(10, 1, 100), camino(10), false);
    escribir("03_camino_100", pesosUniformes(100, 1, 100), camino(100));
    escribir("04_ciclo_par_10", pesosIguales(10), ciclo(10), false);
    escribir("05_ciclo_impar_11", pesosIguales(11), ciclo(11), false);
    {
        // Centro barato: el optimo es quitar solo el centro
        vector<double> w = pesosUniformes(20, 10, 100);
        w[0] = 1;
        escribir("06_estrella_centro_barato", w, estrella(20));
        // Centro muy caro: el optimo es quitar todas las hojas
        w = pesosUniformes(20, 1, 5);
        w[0] = 1000;
        escribir("07_estrella_centro_caro", w, estrella(20));
    }
    escribir("08_completo_10_iguales", pesosIguales(10), completo(10));
    escribir("09_completo_50", pesosUniformes(50, 1, 100), completo(50));
    {
        // Bipartito: lado pequeno caro, lado grande barato
        vector<double> w = pesosUniformes(5, 50, 100);
        vector<double> b = pesosUniformes(20, 1, 10);
        w.insert(w.end(), b.begin(), b.end());
        escribir("10_bipartito_5x20", w, bipartitoCompleto(5, 20));
    }
    escribir("11_triangulos_disjuntos", pesosUniformes(30, 1, 100), triangulos(10));

    // ---- 2. Peor caso para pricing: emparejamiento con pesos iguales
    // (pricing coge los dos extremos de cada arista: factor 2 del optimo)
    escribir("12_emparejamiento_10_iguales", pesosIguales(10), emparejamiento(10));
    escribir("13_emparejamiento_100_iguales", pesosIguales(100), emparejamiento(100));
    escribir("14_emparejamiento_900_iguales", pesosIguales(900), emparejamiento(900));
    escribir("15_emparejamiento_900_aleatorio", pesosUniformes(900, 1, 100), emparejamiento(900));

    // ---- 3. Otras estructuras de tamano medio y grande
    escribir("16_rejilla_10x10", pesosUniformes(100, 1, 100), rejilla(10, 10));
    escribir("17_rejilla_30x30", pesosUniformes(900, 1, 100), rejilla(30, 30));
    escribir("18_arbol_100", pesosUniformes(100, 1, 100), arbolAleatorio(100));
    escribir("19_arbol_900", pesosUniformes(900, 1, 100), arbolAleatorio(900));
    escribir("20_completo_200_iguales", pesosIguales(200), completo(200));

    // ---- 4. Mismo grafo (N=100, M=500) con distintas distribuciones de pesos
    {
        Aristas a = aleatorio(100, 500);
        escribir("21_pesos_iguales", pesosIguales(100), a);
        escribir("22_pesos_enteros_1_10", pesosEnteros(100, 1, 10), a);
        escribir("23_pesos_uniformes_1_1000", pesosUniformes(100, 1, 1000), a);
        escribir("24_pesos_dispares", pesosDispares(100, 0.01, 10000), a);
    }

    // ---- 5. Mismo grafo con distinto orden de aristas (pricing depende del orden)
    {
        vector<double> w = pesosUniformes(50, 1, 100);
        Aristas a = aleatorio(50, 150);
        escribir("25_orden_a", w, a);
        escribir("26_orden_b", w, a);
        escribir("27_orden_c", w, a);
    }

    // ---- 6. Aleatorios: tamanos x densidades (para comparar eficiencia)
    int contador = 28;
    for (int n : {10, 25, 50, 100, 200, 300, 400, 500, 600, 700, 800, 900}) {
        long long maxM = 1LL * n * (n - 1) / 2;
        struct Densidad { const char* nombre; long long m; };
        vector<Densidad> dens = {
            {"minima", (n + 1) / 2},          // M = N/2
            {"dispersa", 2LL * n},            // grado medio ~4
            {"media", maxM / 10},             // 10% de aristas
            {"densa", maxM / 2},              // 50% de aristas
        };
        long long anterior = 0;
        for (auto& d : dens) {
            long long m = max(min(d.m, maxM), (long long)(n + 1) / 2);
            // En grafos pequenos el 10% puede quedar por debajo de 2N: lo omitimos
            if (m <= anterior) continue;
            anterior = m;
            char nombre[64];
            snprintf(nombre, sizeof nombre, "%02d_aleatorio_%s_%d", contador++, d.nombre, n);
            escribir(nombre, pesosUniformes(n, 1, 100), aleatorio(n, m));
        }
    }

    // ---- 7. Limite superior del enunciado: N = 900 completo
    escribir(to_string(contador++) + "_completo_900", pesosUniformes(900, 1, 100), completo(900));

    printf("\n%d ficheros generados en %s\n", generados, carpeta.c_str());
    return 0;
}
