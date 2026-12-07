#include "EtatObstacle.hpp"

// liste d'initialisation : vivant_ reçoit la valeur avant l'entrée dans le corps du constructeur
EtatObstacle::EtatObstacle(bool vivant) : vivant_(vivant) {}

bool EtatObstacle::estVivante() const { return vivant_; }

bool EtatObstacle::estObstacle() const { return true; }

// Un obstacle ne change pas : on renvoie l'objet lui-même (*this).
// Paramètres sans nom car inutilisés.
const EtatCellule& EtatObstacle::evoluer(const Regle&, int) const { return *this; }

char EtatObstacle::symbole() const { return vivant_ ? '3' : '2'; }
