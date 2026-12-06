#pragma once
#include <memory>
#include "Grille.hpp"
#include "Regle.hpp"

/** Orchestre les itérations. Ne connaît ni l'affichage ni les fichiers. */
class Jeu {
public:
    /** Lance std::invalid_argument si regle est nulle. */
    Jeu(Grille grille, std::unique_ptr<Regle> regle);

    /** Calcule une itération. Renvoie true si la grille a changé. */
    bool avancer();

    /** Au plus nbMaxIterations itérations, s'arrête si la grille est stable. */
    void executer(int nbMaxIterations);

    const Grille& grille() const { return grille_; }
    int iteration() const { return iteration_; }

private:
    Grille grille_;
    std::unique_ptr<Regle> regle_;
    int iteration_;
};
