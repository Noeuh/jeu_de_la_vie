#pragma once
#include "EtatCellule.hpp"

/** Cellule morte : demande à la règle si elle naît. */
class EtatMort : public EtatCellule {
public:
    bool estVivante() const override;
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const override;
    char symbole() const override;
};
