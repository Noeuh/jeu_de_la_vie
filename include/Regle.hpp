#pragma once

/** Interface (pattern Strategy) : règle d'évolution d'une cellule. */
class Regle {
public:
    virtual ~Regle() = default;

    /** La cellule sera-t-elle vivante à l'itération suivante ? */
    virtual bool seraVivante(bool estVivante, int nbVoisinesVivantes) const = 0;
};
