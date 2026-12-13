#include "Grafo.hpp"
#include "lineal.hpp"
#include "ortools/linear_solver/linear_solver.h"

using namespace operations_research;

void resolver(std::list<Vertice>& excluidos, double& pesoExcluidos, const grafo& g) {
    excluidos.clear();

    std::unique_ptr<MPSolver> solver(MPSolver::CreateSolver("SCIP"));

    const double infinito = solver->infinity();
    
    std::vector<MPVariable*> x(g.vertices.size());
    for (size_t i = 0; i < g.vertices.size(); ++i) {
        x[i] = solver->MakeNumVar(0.0, 1.0, "x_" + std::to_string(g.vertices[i].id));
    }

    for (const auto& [u, v] : g.aristas) { 
        MPConstraint* ct = solver->MakeRowConstraint(1.0, infinito);
        ct->SetCoefficient(x[u], 1.0);
        ct->SetCoefficient(x[v], 1.0);
    }

    MPObjective* const objetivo = solver->MutableObjective();
    for (size_t i = 0; i < g.vertices.size(); ++i) {
        objetivo->SetCoefficient(x[i], g.vertices[i].peso);
    }
    objetivo->SetMinimization();

    const MPSolver::ResultStatus status = solver->Solve();
    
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