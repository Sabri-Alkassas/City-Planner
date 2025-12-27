#include "Simulation.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

Simulation::Simulation(Ville& ville) : ville(ville) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}


void Simulation::demarrerCycle() {
    cycleActuel++;
    std::cout << "=== Debut du cycle " << cycleActuel << " ===" << std::endl;

    double eauCons = 0, elecCons = 0;
    ville.calculerConsommationTotale(eauCons, elecCons);

    ville.setBudget(ville.getBudget() - (eauCons + elecCons) * 0.1);
    std::cout << "Consommation totale d'eau: " << eauCons
              << ", d'électricité: " << elecCons << std::endl;

    ville.calculerSatisfaction();
    std::cout << "Population: " << ville.getPopulation()
              << ", Satisfaction: " << ville.getSatisfaction() << std::endl;


    declencherEvenement();
}

void Simulation::terminerCycle() {
    std::cout << "=== Fin du cycle " << cycleActuel << " ===" << std::endl;
}

void Simulation::declencherEvenement() {
    int r = std::rand() % 100;
    if (r < 20) {
        int eventType = std::rand() % 3;
        switch (eventType) {
            case 0:
                std::cout << "Evenement: Nuée de pigeons géants! (-15% satisfaction)" << std::endl;
                ville.setSatisfaction(ville.getSatisfaction() * 0.85);
                break;
            case 1:
                std::cout << "Evenement: Panne de courant! (Consommation +50%)" << std::endl;

                ville.setBudget(ville.getBudget() * 0.5);
                break;
            case 2:
                std::cout << "Evenement: Jardiniers en grève! (-20% satisfaction)" << std::endl;
                ville.setSatisfaction(ville.getSatisfaction() * 0.8);
                break;
        }
    }
}

const Ville& Simulation::getVille() const {
    return ville;
}

Ville& Simulation::getVille() {
    return ville;
}

int Simulation::getCycleActuel() const {
    return cycleActuel;
}
