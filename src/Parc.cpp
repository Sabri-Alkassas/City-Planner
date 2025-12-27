#include "Parc.hpp"
#include "Ville.hpp"
#include <iostream>

Parc::Parc(int id,
           const std::string& nom,
           double surface,
           double effetBienEtre,
           double consommationEau,
           double consommationElectricite)
    : Batiment(
          id,
          nom,
          "Parc",
          consommationEau,
          consommationElectricite,
          effetBienEtre,
          300  
      ),
      surface(surface),
      effetBienEtre(effetBienEtre)
{
}

void Parc::ameliorerBienEtre(Ville& ville) const {
    // Called during simulation cycle
    ville.setSatisfaction(ville.getSatisfaction() + effetBienEtre);
}

double Parc::getEffetBienEtre() const {
    return effetBienEtre;
}

void Parc::afficherDetails() const {
    Batiment::afficherDetails();
    std::cout << "  Surface        : " << surface << '\n';
    std::cout << "  Effet bien-etre: " << effetBienEtre << '\n';
}
