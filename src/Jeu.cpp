#include "Jeu.hpp"
#include <stdexcept>
#include <utility>

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle)
    : grille_(std::move(grille)), regle_(std::move(regle)), iteration_(0) {
    if (!regle_) {
        throw std::invalid_argument("Jeu : la règle ne peut pas être nulle");
    }
}

bool Jeu::avancer() {
    Grille suivante = grille_.calculerSuivante(*regle_);
    const bool aChange = !suivante.estEgale(grille_);
    grille_ = std::move(suivante);
    ++iteration_;
    return aChange;
}

void Jeu::executer(int nbMaxIterations) {
    for (int i = 0; i < nbMaxIterations; ++i) {
        if (!avancer()) break;
    }
}
