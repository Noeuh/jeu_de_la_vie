#pragma once
#include <memory>
#include <vector>
#include "Cellule.hpp"
#include "Topologie.hpp"

class Regle;

// Tableau rectangulaire de cellules.
class Grille {
public:
    // sans topologie (nullptr), la grille est bornée.
    // Lance invalid_argument si une dimension est <= 0.
    Grille(int largeur, int hauteur, std::shared_ptr<const Topologie> topologie = nullptr);

    int largeur() const { return largeur_; }
    int hauteur() const { return hauteur_; }

    // une version pour modifier la cellule, une pour la lire sur une grille const
    Cellule& cellule(int x, int y);
    const Cellule& cellule(int x, int y) const;

    // calcule l'itération suivante dans une nouvelle grille, sans modifier celle-ci
    Grille calculerSuivante(const Regle& regle) const;

    bool estEgale(const Grille& autre) const;

private:
    int largeur_;
    int hauteur_;
    std::vector<Cellule> cellules_;  // à plat : la cellule (x, y) est à l'indice y * largeur_ + x
    // shared_ptr : la grille suivante réutilise la même topologie, et la grille reste copiable
    std::shared_ptr<const Topologie> topologie_;
};
