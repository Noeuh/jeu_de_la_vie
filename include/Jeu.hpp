#pragma once
#include <memory>
#include "Grille.hpp"
#include "Regle.hpp"

// Fait avancer la simulation. Il ne connaît ni l'affichage ni les fichiers.
class Jeu {
public:
    // lance invalid_argument si la règle est nulle
    Jeu(Grille grille, std::unique_ptr<Regle> regle);

    // fait une itération, renvoie false si la grille n'a pas changé
    bool avancer();

    // fait au plus nbMaxIterations itérations, s'arrête si la grille est stable
    void executer(int nbMaxIterations);

    const Grille& grille() const { return grille_; }
    int iteration() const { return iteration_; }

private:
    Grille grille_;
    // unique_ptr : le jeu est le seul propriétaire de la règle (Regle est abstraite,
    // on la manipule par pointeur)
    std::unique_ptr<Regle> regle_;
    int iteration_;
};
