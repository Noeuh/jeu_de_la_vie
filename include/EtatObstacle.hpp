#pragma once
#include "EtatCellule.hpp"

/**
 * Cellule obstacle (extension) : son état ne change jamais.
 * Une seule classe paramétrée par "vivant" (évite la duplication
 * entre obstacle vivant et obstacle mort : seule une valeur diffère).
 */
class EtatObstacle : public EtatCellule {
public:
    explicit EtatObstacle(bool vivant);

    bool estVivante() const override;
    bool estObstacle() const override;
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const override;
    char symbole() const override;

private:
    bool vivant_;
};
