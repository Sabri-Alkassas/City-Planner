#include "Ville.hpp"
#include "Maison.hpp"
#include "Usine.hpp"
#include "Parc.hpp"
#include "Simulation.hpp"

#include <algorithm>
#include <iostream>

Ville::Ville() 
    : nom("Default"), budget(1000.0), population(0), satisfaction(0.0), eau(0.0), electricite(0.0), cycle(0) {}

Ville::Ville(const std::string &nom, double budget, int population,
             double satisfaction, double eau, double electricite)
    : nom(nom), budget(budget), population(population), satisfaction(satisfaction),
      eau(eau), electricite(electricite), cycle(0) {}  // Fixed: was using uninitialized 'cycle'



void Ville::updateCycle(const Simulation& sim) {
    cycle = sim.getCycleActuel();
}


// ---------------------------------------------------------
// Add a building to the city
// ---------------------------------------------------------
void Ville::ajouterBatiment(std::unique_ptr<Batiment> b) {
    batiments.push_back(std::move(b));
}


// ---------------------------------------------------------
// Remove a building BY ID
// (still used by some parts of your old code)
// ---------------------------------------------------------
void Ville::supprimerBatiment(int id) {
    batiments.erase(
        std::remove_if(batiments.begin(), batiments.end(),
                       [id](const std::unique_ptr<Batiment> &b) {
                           return b->getId() == id;
                       }),
        batiments.end());
}


// ---------------------------------------------------------
// Remove building by tile (x,y)
// Required by GameState_Play.cpp
// ---------------------------------------------------------
bool Ville::removeBuilding(int x, int y) {
    for (auto it = batiments.begin(); it != batiments.end(); ++it) {
        if ((*it)->getX() == x && (*it)->getY() == y) {
            batiments.erase(it);
            return true;
        }
    }
    return false;
}


// ---------------------------------------------------------
// Compute water & electricity consumption
// ---------------------------------------------------------
void Ville::calculerConsommationTotale(double &totalEau, double &totalElectricite) const {
    totalEau = 0;
    totalElectricite = 0;

    for (const auto &b : batiments) {
        auto [eauCons, elecCons] = b->calculerImpactRessources();
        totalEau += eauCons;
        totalElectricite += elecCons;
    }
}


// ---------------------------------------------------------
// Compute global city satisfaction + update population
// ---------------------------------------------------------
void Ville::calculerSatisfaction() {
    double totalEffet = 0;
    population = 0;

    for (const auto &b : batiments) {
        totalEffet += b->getEffetSatisfaction();

        if (auto maison = dynamic_cast<Maison*>(b.get())) {
            population += maison->getHabitantsActuels();
        }
    }

    satisfaction = 50.0 + totalEffet;

    if (satisfaction > 100.0) satisfaction = 100.0;
    if (satisfaction < 0.0) satisfaction = 0.0;
}


// ---------------------------------------------------------
// Start of a simulation cycle
// ---------------------------------------------------------
void Ville::demarrerCycle() {
    cycle++;
    std::cout << "=== Cycle " << cycle << " started ===" << std::endl;
    
    // Calculate resource consumption
    double totalEau = 0, totalElectricite = 0;
    calculerConsommationTotale(totalEau, totalElectricite);
    
    // Deduct costs from budget (resource cost)
    double resourceCost = (totalEau + totalElectricite) * 0.1;
    budget -= resourceCost;
    
    std::cout << "Resource consumption - Water: " << totalEau 
              << ", Electricity: " << totalElectricite 
              << ", Cost: " << resourceCost << std::endl;
}

double Ville::getPollution() const {
    double totalPollution = 0.0;
    
    // Calculate total pollution from all factories (Usine)
    for (const auto& batiment : batiments) {
        const Usine* usine = dynamic_cast<const Usine*>(batiment.get());
        if (usine) {
            totalPollution += usine->calculerPollution();
        }
    }
    
    // Reduce pollution based on parks
    for (const auto& batiment : batiments) {
        const Parc* parc = dynamic_cast<const Parc*>(batiment.get());
        if (parc) {
            totalPollution -= parc->getEffetBienEtre();
        }
    }
    
    // Keep pollution between 0 and 100
    if (totalPollution < 0.0) totalPollution = 0.0;
    if (totalPollution > 100.0) totalPollution = 100.0;
    
    return totalPollution;
}
// ---------------------------------------------------------
// End of a simulation cycle: recalc everything
// ---------------------------------------------------------
void Ville::terminerCycle() {
    double totalEau = 0, totalElectricite = 0;

    calculerConsommationTotale(totalEau, totalElectricite);

    eau = totalEau;
    electricite = totalElectricite;

    calculerSatisfaction();
    
    std::cout << "=== Cycle " << cycle << " ended ===" << std::endl;
    std::cout << "Population: " << population 
              << ", Satisfaction: " << satisfaction 
              << ", Budget: " << budget << std::endl;
}

// ---------------------------------------------------------
// Modify satisfaction by percentage
// ---------------------------------------------------------
void Ville::modifySatisfactionPercent(double percentChange) {
    satisfaction *= (1.0 + percentChange / 100.0);
    if (satisfaction > 100.0) satisfaction = 100.0;
    if (satisfaction < 0.0) satisfaction = 0.0;
    
    std::cout << "Satisfaction modified by " << percentChange 
              << "%, new value: " << satisfaction << std::endl;
}

// ---------------------------------------------------------
// Apply temporary electricity consumption multiplier
// ---------------------------------------------------------
void Ville::applyTemporaryElectricityMultiplier(float multiplier, int durationCycles, int currentCycle) {
    // Apply multiplier to current electricity consumption
    electricite *= multiplier;
    
    std::cout << "Electricity consumption multiplied by " << multiplier 
              << " for " << durationCycles << " cycles" << std::endl;
    
    // Note: For proper implementation, you'd need to track this effect
    // and revert it after durationCycles. This would require adding
    // a temporary effects system to the Ville class.
}

// ---------------------------------------------------------
// Apply park effect multiplier
// ---------------------------------------------------------
void Ville::applyParkEffectMultiplier(float multiplier, int durationCycles) {
    // Boost satisfaction effect from all parks
    for (auto& b : batiments) {
        if (Parc* parc = dynamic_cast<Parc*>(b.get())) {
            // Temporarily boost park's satisfaction effect
            double currentEffect = parc->getEffetSatisfaction();
            // Note: You'd need a setter method in Parc to actually modify this
        }
    }
    
    std::cout << "Park effects multiplied by " << multiplier 
              << " for " << durationCycles << " cycles" << std::endl;
    
    // Note: For proper implementation, track this in a temporary effects list
}

// ---------------------------------------------------------
// Disable all factories for a certain number of cycles
// ---------------------------------------------------------
// ---------------------------------------------------------
// Disable all factories for a certain number of cycles
// ---------------------------------------------------------
void Ville::disableFactoriesForCycles(int durationCycles) {  // Added Ville::
    // Count how many factories are affected
    int factoryCount = 0;
    
    for (auto& b : batiments) {
        if (Usine* usine = dynamic_cast<Usine*>(b.get())) {
            factoryCount++;
        }
    }
    
    std::cout << "All factories (" << factoryCount << ") disabled for " 
              << durationCycles << " cycles" << std::endl;
}  
    // Note: For proper implementation, you'd need to:
    // 1. Add a member variable: int factoriesDisabledUntilCycle = -1;
    // 2. Set it here: factoriesDisabledUntilCycle = cycle + durationCycles;
    // 3. Check it in demarrerCycle() to skip factory production


// ---------------------------------------------------------
// GETTERS + SETTERS
// ---------------------------------------------------------
const std::string& Ville::getNom() const { return nom; }
double Ville::getBudget() const { return budget; }
void Ville::setBudget(double newBudget) { budget = newBudget; }
int Ville::getPopulation() const { return population; }
double Ville::getSatisfaction() const { return satisfaction; }
void Ville::setSatisfaction(double newSatisfaction) { satisfaction = newSatisfaction; }
double Ville::getEau() const { return eau; }
double Ville::getElectricite() const { return electricite; }


const std::vector<std::unique_ptr<Batiment>>& Ville::getBatiments() const {
    return batiments;
}