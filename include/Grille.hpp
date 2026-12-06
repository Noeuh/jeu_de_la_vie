#pragma once
#include <memory>
#include <vector>
#include "Cellule.hpp"
#include "Topologie.hpp"

class Regle;

/**
 * Grille rectangulaire de cellules (stockage à plat : index = y * largeur + x).
 * Copiable : la topologie est partagée (shared_ptr vers un objet const).
 */
class Grille {
public:
    /** topologie == nullptr => TopologieBornee. Lance std::invalid_argument si dimensions <= 0. */
    Grille(int largeur, int hauteur, std::shared_ptr<const Topologie> topologie = nullptr);

    int largeur() const { return largeur_; }
    int hauteur() const { return hauteur_; }

    Cellule& cellule(int x, int y);
    const Cellule& cellule(int x, int y) const;

    /** Double buffering : lit this (génération t), construit la génération t+1. */
    Grille calculerSuivante(const Regle& regle) const;

    bool estEgale(const Grille& autre) const;

private:
    int largeur_;
    int hauteur_;
    std::vector<Cellule> cellules_;
    std::shared_ptr<const Topologie> topologie_;
};
