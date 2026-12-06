#pragma once
#include "Topologie.hpp"

/** Les bords sont des murs : une cellule de bord a moins de 8 voisines. */
class TopologieBornee : public Topologie {
public:
    int compterVoisinesVivantes(const Grille& grille, int x, int y) const override;
};
