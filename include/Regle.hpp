#pragma once

// Interface d'une règle d'évolution : permet de changer de règle sans toucher au reste.
class Regle {
public:
    virtual ~Regle() = default;

    // la cellule sera-t-elle vivante à l'itération suivante ?
    virtual bool seraVivante(bool estVivante, int nbVoisinesVivantes) const = 0;
};
