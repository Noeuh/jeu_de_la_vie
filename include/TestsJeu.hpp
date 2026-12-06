#pragma once
#include <memory>
#include "Grille.hpp"
#include "Regle.hpp"

/**
 * Test unitaire paramétré : applique n itérations à "initiale" avec "regle"
 * et vérifie que le résultat est égal à "attendue".
 */
bool verifierGrilleApres(const Grille& initiale, const Grille& attendue,
                         int n, std::unique_ptr<Regle> regle);

/** Exécute tous les tests. Renvoie le nombre d'échecs (0 = tout est bon). */
int lancerTousLesTests();
