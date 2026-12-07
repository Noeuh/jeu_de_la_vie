#pragma once
#include "EtatCellule.hpp"

// Cellule obstacle (bonus) : elle ne change jamais d'état.
// Une seule classe pour obstacle vivant et mort, seule la valeur de vivant_ change.
class EtatObstacle : public EtatCellule {
public:
    explicit EtatObstacle(bool vivant);

    bool estVivante() const override;
    bool estObstacle() const override;
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const override;
    char symbole() const override;

private:
    bool vivant_;  // le "_" marque un attribut privé
};
