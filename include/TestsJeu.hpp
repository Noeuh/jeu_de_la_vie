#pragma once
#include <memory>
#include "Grille.hpp"
#include "Regle.hpp"

// Fait avancer la grille initiale de n itérations et vérifie qu'on obtient la grille attendue.
bool verifierGrilleApres(const Grille& initiale, const Grille& attendue,
                         int n, std::unique_ptr<Regle> regle);

// Lance tous les tests, renvoie le nombre d'échecs.
int lancerTousLesTests();
