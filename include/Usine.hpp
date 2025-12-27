#ifndef USINE_HPP
#define USINE_HPP

#include "Batiment.hpp"
class Ville; 


class Usine : public Batiment {
public:
    Usine(int id, const std::string &nom, double productionRessources, double pollution,
          double consommationEau, double consommationElectricite, double effetSatisfaction);
    void produireRessources(Ville &ville) const;
    double calculerPollution() const;
    virtual void afficherDetails() const override;

private:
    double productionRessources;
    double pollution;
};

#endif 
