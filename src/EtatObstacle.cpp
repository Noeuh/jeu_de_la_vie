#include "EtatObstacle.hpp"

EtatObstacle::EtatObstacle(bool vivant) : vivant_(vivant) {}

bool EtatObstacle::estVivante() const { return vivant_; }

bool EtatObstacle::estObstacle() const { return true; }

// Un obstacle ne change jamais d'état : la règle n'est même pas consultée.
const EtatCellule& EtatObstacle::evoluer(const Regle&, int) const { return *this; }

char EtatObstacle::symbole() const { return vivant_ ? '3' : '2'; }
