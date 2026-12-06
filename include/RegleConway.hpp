#pragma once
#include "Regle.hpp"

/** Règles classiques : naissance à 3 voisines, survie à 2 ou 3. */
class RegleConway : public Regle {
public:
    bool seraVivante(bool estVivante, int nbVoisinesVivantes) const override;
};
