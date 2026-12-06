#pragma once
#include <SFML/Graphics.hpp>
#include "Grille.hpp"

/** Dessine une grille (lecture seule) dans une cible SFML. */
class AfficheurGrille {
public:
    explicit AfficheurGrille(int tailleCellule);

    void dessiner(sf::RenderTarget& cible, const Grille& grille) const;
    int tailleCellule() const { return tailleCellule_; }

private:
    int tailleCellule_;
};
