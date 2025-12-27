#include "Usine.hpp"
#include "Ville.hpp"
#include <iostream>

Usine::Usine(int id,
             const std::string& nom,
             double productionRessources,
             double pollution,
             double consommationEau,
             double consommationElectricite,
             double effetSatisfaction)
    : Batiment(
          id,
          nom,
          "Usine",
          consommationEau,
          consommationElectricite,
          effetSatisfaction,
          500   // 🔹 BUILD COST
      ),
      productionRessources(productionRessources),
      pollution(pollution)
{
}

void Usine::produireRessources(Ville& ville) const {
    // Called once per simulation cycle
    ville.setBudget(ville.getBudget() + productionRessources);
}

double Usine::calculerPollution() const {
    return pollution;
}

void Usine::afficherDetails() const {
    Batiment::afficherDetails();
    std::cout << "  Production / cycle : " << productionRessources << '\n';
    std::cout << "  Pollution          : " << pollution << '\n';
}
