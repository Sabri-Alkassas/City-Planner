#ifndef BATIMENT_HPP
#define BATIMENT_HPP

#include <string>
#include <utility>

class Batiment {
public:
    Batiment(int id, const std::string &nom, const std::string &type,
             double consommationEau, double consommationElectricite, double effetSatisfaction,int buildCost);
    virtual ~Batiment();

    int getId() const;
    std::pair<double, double> calculerImpactRessources() const;
    virtual void afficherDetails() const;

    double getEffetSatisfaction() const; 

    void setPosition(int tileX, int tileY);
    int getX() const;
    int getY() const;
    int getBuildCost() const;
    int getNom() const ;


protected:
    int id;
    std::string nom;
    std::string type;
    double consommationEau;
    double consommationElectricite;
    double effetSatisfaction;
    int buildCost;
    int posX = -1;
    int posY = -1;

};

#endif
