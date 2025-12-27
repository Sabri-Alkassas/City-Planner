#include "Maison.hpp"
#include <iostream>

Maison::Maison(int id,
               const std::string& nom,
               int capaciteHabitants,
               int habitantsActuels,
               double consommationEau,
               double consommationElectricite,
               double effetSatisfaction)
    : Batiment(
          id,
          nom,
          "Habitation",
          consommationEau,
          consommationElectricite,
          effetSatisfaction,
          200   // 🔹 BUILD COST
      ),
      capaciteHabitants(capaciteHabitants),
      habitantsActuels(habitantsActuels)
{
}

void Maison::ajouterHabitants(int nb) {
    habitantsActuels += nb;
    if (habitantsActuels > capaciteHabitants) {
        habitantsActuels = capaciteHabitants;
    }
}

void Maison::retirerHabitants(int nb) {
    habitantsActuels -= nb;
    if (habitantsActuels < 0) {
        habitantsActuels = 0;
    }
}

int Maison::getHabitantsActuels() const {
    return habitantsActuels;
}

void Maison::afficherDetails() const {
    Batiment::afficherDetails();
    std::cout << "  Capacite habitants : " << capaciteHabitants << '\n';
    std::cout << "  Habitants actuels  : " << habitantsActuels << '\n';
}
