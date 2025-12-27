#ifndef PARC_HPP
#define PARC_HPP

#include "Batiment.hpp"
class Ville;  


class Parc : public Batiment {
public:
    Parc(int id, const std::string &nom, double surface, double effetBienEtre,
         double consommationEau = 0.0, double consommationElectricite = 0.0);
    void ameliorerBienEtre(Ville &ville) const;
    virtual void afficherDetails() const override;

    double getEffetBienEtre() const;

private:
    double surface;
    double effetBienEtre;
};

#endif 
