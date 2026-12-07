#pragma once
#include <SFML/Graphics.hpp>
#include "Grille.hpp"

// Dessine une grille avec SFML, sans jamais la modifier.
class AfficheurGrille {
public:
    explicit AfficheurGrille(int tailleCellule);

    // sf::RenderTarget : tout ce dans quoi on peut dessiner, dont la fenêtre
    void dessiner(sf::RenderTarget& cible, const Grille& grille) const;
    int tailleCellule() const { return tailleCellule_; }

private:
    int tailleCellule_;  // côté d'une cellule en pixels
};
