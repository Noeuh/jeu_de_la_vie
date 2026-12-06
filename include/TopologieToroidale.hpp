#pragma once
#include "Topologie.hpp"

/** Grille torique : les extrémités sont adjacentes (lignes et colonnes). */
class TopologieToroidale : public Topologie {
public:
    int compterVoisinesVivantes(const Grille& grille, int x, int y) const override;
};
