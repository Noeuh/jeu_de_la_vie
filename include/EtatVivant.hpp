#pragma once
#include "EtatCellule.hpp"

/** Cellule vivante : demande à la règle si elle survit. */
class EtatVivant : public EtatCellule {
public:
    bool estVivante() const override;
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const override;
    char symbole() const override;
};
