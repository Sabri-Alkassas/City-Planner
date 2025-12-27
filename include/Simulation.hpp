#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "Ville.hpp"

class Simulation {
public:
    Simulation(Ville& ville);
    
    // Add these missing method declarations:
    void demarrerCycle();
    void terminerCycle();
    void declencherEvenement();
    int getCycleActuel() const;
    
    // Existing methods:
    Ville& getVille();
    const Ville& getVille() const;
    
private:
    Ville& ville;
    int cycleActuel = 0;  // Add this member variable too
};

#endif