//AUTORES: Ciro Fustero Zumeta (NIP: 900506) y Hector Esteban Ortiz (NIP: 898030)

//Algoritmo basado en programacion lineal para la cobertura de vertices de
//peso minimo. Hacemos relajacion lineal del problema con OR-Tools y
//redondeamos la solucion, lo que da un algoritmo 2-aproximado.

#include "Grafo.hpp"
#include "lineal.hpp"
#include "ortools/linear_solver/linear_solver.h"

using namespace operations_research;

//Funcion que calcula los encargos que hay que rechazar resolviendo la
//relajacion lineal del problema y redondeando su solucion
//excluidos son los encargos rechazados y pesoExcluidos la suma de los beneficios de dichos encargps
void resolver(std::list<Vertice>& excluidos, double& pesoExcluidos, const grafo& g) {
    excluidos.clear();

    //Usamos el solver SCIP de OR-Tools 
    std::unique_ptr<MPSolver> solver(MPSolver::CreateSolver("SCIP"));

    const double infinito = solver->infinity();

    //Una variable continua x_i entre 0 y 1 por cada encargo porque si fueran enteras entonces no sería aproximado
    std::vector<MPVariable*> x(g.vertices.size());
    for (size_t i = 0; i < g.vertices.size(); ++i) {
        x[i] = solver->MakeNumVar(0.0, 1.0, "x_" + std::to_string(g.vertices[i].id));
    }

    //Por cada incompatibilidad (u, v) anadimos la restriccion x_u + x_v >= 1, es decir, tenemos que rechazar al menos uno de los dos encargos
    for (const auto& [u, v] : g.aristas) {
        MPConstraint* ct = solver->MakeRowConstraint(1.0, infinito);
        ct->SetCoefficient(x[u], 1.0);
        ct->SetCoefficient(x[v], 1.0);
    }

    //Objetivo: minimizar el beneficio perdido (suma de peso_i * x_i)
    MPObjective* const objetivo = solver->MutableObjective();
    for (size_t i = 0; i < g.vertices.size(); ++i) {
        objetivo->SetCoefficient(x[i], g.vertices[i].peso);
    }
    objetivo->SetMinimization();

    const MPSolver::ResultStatus status = solver->Solve();

    //Rechazamos los encargos con x_i >= 0,5. Como x_u + x_v >= 1, en una incompatibilidad al menos
    //uno llega a 0,5, asi que se quita siempre al menos uno de los dos encargos incompatibles.
    pesoExcluidos = 0.0;
    if (status == MPSolver::OPTIMAL || status == MPSolver::FEASIBLE) {
        for (size_t i = 0; i < g.vertices.size(); ++i) {
            cout << "Variable x_" << g.vertices[i].id << " = " << x[i]->solution_value() << std::endl;
            if (x[i]->solution_value() >= 0.5) {
                excluidos.push_back(g.vertices[i]);
                pesoExcluidos += g.vertices[i].peso;
            }
        }
    }
}
