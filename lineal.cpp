#include "Grafo_lineal.hpp"
#include "ortools/linear_solver/linear_solver.h"

using namespace operations_research;

void resolver(std::list<Vertice>& excluidos, int& pesoExcluidos, const Grafo_lineal& g) {
    excluidos.clear();

    std::unique_ptr<MPSolver> solver(MPSolver::CreateSolver("SCIP"));

    const double infinito = solver->infinity();
    
    std::unordered_map<int, MPVariable*> x;
    for (const Vertice& v : g.obtenerVertices()) {
        x[v.id] = solver->MakeBoolVar("x_" + std::to_string(v.id));
    }

    for (const auto& [u, v] : g.obtenerAristas()) { 
        MPConstraint* ct = solver->MakeRowConstraint(1.0, infinito);
        ct->SetCoefficient(x[u], 1.0);
        ct->SetCoefficient(x[v], 1.0);
    }

    MPObjective* const objetivo = solver->MutableObjective();
    for (const Vertice& v : g.obtenerVertices()) {
        objetivo->SetCoefficient(x[v.id], v.peso);
    }
    objetivo->SetMinimization();

    const MPSolver::ResultStatus status = solver->Solve();
    
    if (status == MPSolver::OPTIMAL || status == MPSolver::FEASIBLE) {
        pesoExcluidos = 0;
        for (const Vertice& v : g.obtenerVertices()) {
            if (x[v.id]->solution_value() > 0.5) {
                excluidos.push_back(v);
                pesoExcluidos += v.peso;
            }
        }
    }
}