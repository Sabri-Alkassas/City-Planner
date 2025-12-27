#include "Batiment.hpp"
#include <iostream>

Batiment::Batiment(int id,
                   const std::string &nom,
                   const std::string &type,
                   double consommationEau,
                   double consommationElectricite,
                   double effetSatisfaction,
                   int buildCost)
    : id(id),
      nom(nom),
      type(type),
      consommationEau(consommationEau),
      consommationElectricite(consommationElectricite),
      effetSatisfaction(effetSatisfaction),
      buildCost(buildCost),
      posX(-1),
      posY(-1)
{}

Batiment::~Batiment() {}


int Batiment::getNom() const {
    return id;
}

int Batiment::getId() const {
    return id;
}

int Batiment::getBuildCost() const {
    return buildCost;
}


std::pair<double, double> Batiment::calculerImpactRessources() const {
    return { consommationEau, consommationElectricite };
}

double Batiment::getEffetSatisfaction() const {
    return effetSatisfaction;
}

void Batiment::afficherDetails() const {
    std::cout << "Batiment ID : " << id << "\n"
              << "Nom : " << nom << "\n"
              << "Type : " << type << "\n"
              << "Consommation Eau : " << consommationEau << "\n"
              << "Consommation Electricite : " << consommationElectricite << "\n"
              << "Effet Satisfaction : " << effetSatisfaction << "\n"
              << "Position : (" << posX << ", " << posY << ")\n";
}

// ---------- NEW CODE BELOW ----------

void Batiment::setPosition(int x, int y) {
    posX = x;
    posY = y;
}

int Batiment::getX() const {
    return posX;
}

int Batiment::getY() const {
    return posY;
}
