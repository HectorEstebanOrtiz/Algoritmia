// AUTORES: Ciro Fustero Zumeta (NIP: 900506) y Hector Esteban Ortiz (NIP: 898030)

// Programa auxiliar: leemos un fichero de resultados generado por p3 y
// escribimos una fila de la tabla comparativa entre el algoritmo de pricing y
// el de programacion lineal. El script ejecutar3.sh lo llama con cada prueba
// para generar tablaResultados.txt.

// Uso: analizador <archivo_resultado.txt> [0]
//   Con el segundo argumento "0" no se escribe la cabecera de la tabla.

#include <fstream>
#include <iomanip>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>

using namespace std;

// Datos de un algoritmo
struct Resultado {
    string excluidos = "-";  // numero de encargos rechazados
    string peso = "-";       // beneficio perdido
    string tiempo = "-";     // milisegundos
};

// Ancho de cada columna
const int W_TEST = 34, W_NUM = 8, W_PESO = 12, W_RATIO = 11, W_TIEMPO = 13;

// Funcion que obtiene el nombre de la prueba a partir de la ruta del fichero
// de resultados.
string nombrePrueba(const string& ruta) {
    // Quitamos la carpeta y el sufijo "_resultado.txt"
    string nombre = ruta.substr(ruta.find_last_of("/\\") + 1);
    const string sufijo = "_resultado.txt";
    if (nombre.size() > sufijo.size() &&
        nombre.compare(nombre.size() - sufijo.size(), sufijo.size(), sufijo) == 0)
        nombre.erase(nombre.size() - sufijo.size());
    return nombre;
}

// Funcion que calcula el cociente peso pricing / peso programacion lineal
// (1 = mismo resultado, > 1 pricing pierde mas, < 1 pricing pierde menos).
// Devuelve "-" si no hemos podido leer alguno de los pesos o el segundo es 0.
string cociente(const string& a, const string& b) {
    try {
        double x = stod(a), y = stod(b);
        if (y == 0) return "-";
        ostringstream s;
        s << fixed << setprecision(3) << x / y;
        return s.str();
    } catch (...) {
        return "-";
    }
}

// Funcion principal: lee el fichero de resultados y escribe su fila de la tabla
// (y la cabecera, salvo que el segundo argumento sea "0").
int main(int argc, char* argv[]) {
    bool cabecera = true;
    // Verificamos que se haya pasado el nombre del archivo como argumento
    if (argc < 2) {
        cerr << "Error: Faltan argumentos." << endl;
        cerr << "Uso: " << argv[0] << " <archivo_resultado.txt> [0]" << endl;
        return 1;
    } else if (argc == 3 && string(argv[2]) == "0") {
        cabecera = false;  // Con un segundo argumento 0 no mostramos la cabecera
    }

    string filename = argv[1];
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: No se pudo abrir el archivo '" << filename << "'." << endl;
        return 1;
    }

    string n = "-", m = "-", total = "-";
    Resultado pricing, lineal;
    Resultado* actual = nullptr;  // seccion que estamos leyendo

    // Expresiones regulares para capturar los datos
    const string num = "([0-9.eE+-]+)";
    regex r_n("Encargos \\(N\\): " + num);
    regex r_m("Incompatibilidades \\(M\\): " + num);
    regex r_total("Beneficio total: " + num);
    regex r_sec_pricing("=== Pricing ===");
    regex r_sec_lineal("=== Programacion lineal ===");
    regex r_excl("Encargos excluidos \\(([0-9]+)\\)");
    regex r_peso("Peso excluido: *" + num);
    regex r_tiempo("Tiempo de ejecucion: *" + num + " ms");

    smatch match;
    string line;

    // Leemos el archivo linea por linea. Al encontrar el titulo de un algoritmo
    // cambiamos de seccion, y los datos que vienen despues son de ese algoritmo
    while (getline(file, line)) {
        if (regex_search(line, match, r_n)) n = match[1].str();
        else if (regex_search(line, match, r_m)) m = match[1].str();
        else if (regex_search(line, match, r_total)) total = match[1].str();
        else if (regex_search(line, r_sec_pricing)) actual = &pricing;
        else if (regex_search(line, r_sec_lineal)) actual = &lineal;
        else if (actual && regex_search(line, match, r_excl)) actual->excluidos = match[1].str();
        else if (actual && regex_search(line, match, r_peso)) actual->peso = match[1].str();
        else if (actual && regex_search(line, match, r_tiempo)) actual->tiempo = match[1].str();
    }
    file.close();

    // Dibujamos la tabla de resultados
    if (cabecera) {
        cout << "Excl. = encargos rechazados | Peso = beneficio perdido | "
                "Pricing/PL = peso pricing / peso programacion lineal" << endl;
        cout << string(159, '-') << endl;
        cout << left << setw(W_TEST) << "Test"
             << "| " << setw(W_NUM) << "N"
             << "| " << setw(W_NUM) << "M"
             << "| " << setw(W_PESO) << "Benef.total"
             << "| " << setw(W_NUM) << "Excl.Pr"
             << "| " << setw(W_PESO) << "Peso Pr"
             << "| " << setw(W_NUM) << "Excl.PL"
             << "| " << setw(W_PESO) << "Peso PL"
             << "| " << setw(W_RATIO) << "Pricing/PL"
             << "| " << setw(W_TIEMPO) << "t Pr (ms)"
             << "| " << setw(W_TIEMPO) << "t PL (ms)" << endl;
        cout << string(159, '-') << endl;
    }

    // Fila con los datos de esta prueba
    cout << left << setw(W_TEST) << nombrePrueba(filename)
         << "| " << setw(W_NUM) << n
         << "| " << setw(W_NUM) << m
         << "| " << setw(W_PESO) << total
         << "| " << setw(W_NUM) << pricing.excluidos
         << "| " << setw(W_PESO) << pricing.peso
         << "| " << setw(W_NUM) << lineal.excluidos
         << "| " << setw(W_PESO) << lineal.peso
         << "| " << setw(W_RATIO) << cociente(pricing.peso, lineal.peso)
         << "| " << setw(W_TIEMPO) << pricing.tiempo
         << "| " << setw(W_TIEMPO) << lineal.tiempo << endl;

    return 0;
}
