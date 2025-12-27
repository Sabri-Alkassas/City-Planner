#pragma once

#include <string>
#include <memory>
#include <vector>
// #include "Simulation.hpp"  // REMOVE THIS LINE

class Batiment;
class Simulation;  // ADD FORWARD DECLARATION

class Ville {
private:
    std::string nom;
    double budget;
    int population;
    double satisfaction;
    double eau;
    double electricite;
    int cycle;

    std::vector<std::unique_ptr<Batiment>> batiments;

public:
    Ville();
    Ville(const std::string &nom, double budget, int population,
          double satisfaction, double eau, double electricite);
    Ville(const std::string &nom, double budget, int population,
          double satisfaction, double eau, double electricite, int cycle);

    void ajouterBatiment(std::unique_ptr<Batiment> b);
    void supprimerBatiment(int id);

    int getCycleActuel() const { return cycle; }
    void updateCycle(const Simulation& sim);  // Forward declaration is enough here
    bool removeBuilding(int x, int y);
    void demarrerCycle();
    void terminerCycle();
    int getCycle() const { return cycle; }

    void calculerConsommationTotale(double &totalEau, double &totalElectricite) const;
    void calculerSatisfaction();
    void modifySatisfactionPercent(double percentChange);
    void applyTemporaryElectricityMultiplier(float multiplier, int durationCycles, int currentCycle);
    void applyParkEffectMultiplier(float multiplier, int durationCycles);
    void disableFactoriesForCycles(int durationCycles);

    const std::string& getNom() const;
    double getBudget() const;
    void setBudget(double newBudget);
    int getPopulation() const;
    double getSatisfaction() const;
    void setSatisfaction(double newSatisfaction);
    double getEau() const;
    double getElectricite() const;
    double getPollution() const; 

    const std::vector<std::unique_ptr<Batiment>>& getBatiments() const;
};