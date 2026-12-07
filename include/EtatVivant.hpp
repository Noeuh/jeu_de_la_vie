#pragma once
#include "EtatCellule.hpp"

// Cellule vivante.
class EtatVivant : public EtatCellule {
public:
    // override : on redéfinit une méthode virtuelle de la classe mère
    bool estVivante() const override;
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const override;
    char symbole() const override;
};
