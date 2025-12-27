#ifndef MAISON_HPP
#define MAISON_HPP

#include "Batiment.hpp"


class Maison : public Batiment {
public:
    Maison(int id, const std::string &nom, int capaciteHabitants, int habitantsActuels,
           double consommationEau, double consommationElectricite, double effetSatisfaction);
    void ajouterHabitants(int nb);
    void retirerHabitants(int nb);
    virtual void afficherDetails() const override;

    int getHabitantsActuels() const;

private:
    int capaciteHabitants;
    int habitantsActuels;
};

#endif 