#include "Grille.hpp"
#include <cassert>
#include <stdexcept>
#include "EtatCellule.hpp"
#include "Regle.hpp"
#include "TopologieBornee.hpp"

Grille::Grille(int largeur, int hauteur, std::shared_ptr<const Topologie> topologie)
    : largeur_(largeur), hauteur_(hauteur), cellules_(), topologie_(std::move(topologie)) {
    if (largeur <= 0 || hauteur <= 0) {
        throw std::invalid_argument("les dimensions de la grille doivent être strictement positives");
    }
    // pas de topologie fournie : grille bornée
    if (!topologie_) {
        topologie_ = std::make_shared<TopologieBornee>();
    }
    // crée largeur * hauteur cellules (mortes). Le static_cast évite un dépassement d'int.
    cellules_.resize(static_cast<std::size_t>(largeur) * static_cast<std::size_t>(hauteur));
}

Cellule& Grille::cellule(int x, int y) {
    assert(x >= 0 && x < largeur_ && y >= 0 && y < hauteur_);  // vérification en développement
    // passage de (x, y) à un indice du tableau à une dimension
    return cellules_[static_cast<std::size_t>(y) * largeur_ + x];
}

const Cellule& Grille::cellule(int x, int y) const {
    assert(x >= 0 && x < largeur_ && y >= 0 && y < hauteur_);
    return cellules_[static_cast<std::size_t>(y) * largeur_ + x];
}

Grille Grille::calculerSuivante(const Regle& regle) const {
    // On lit cette grille et on écrit dans une autre. Si on modifiait la grille
    // en place, une cellule déjà mise à jour fausserait le calcul de ses voisines.
    Grille suivante(largeur_, hauteur_, topologie_);

    for (int y = 0; y < hauteur_; ++y) {
        for (int x = 0; x < largeur_; ++x) {
            const int n = topologie_->compterVoisinesVivantes(*this, x, y);
            const EtatCellule& nouvelEtat = cellule(x, y).etat().evoluer(regle, n);
            suivante.cellule(x, y).definirEtat(nouvelEtat);
        }
    }
    return suivante;
}

bool Grille::estEgale(const Grille& autre) const {
    if (largeur_ != autre.largeur_ || hauteur_ != autre.hauteur_) return false;
    for (std::size_t i = 0; i < cellules_.size(); ++i) {
        // les états sont partagés : deux états identiques ont la même adresse
        if (&cellules_[i].etat() != &autre.cellules_[i].etat()) return false;
    }
    return true;
}
