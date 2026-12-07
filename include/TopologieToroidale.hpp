#pragma once
#include "Topologie.hpp"

// Les bords sont collés entre eux (bonus) : chaque cellule a toujours 8 voisines.
class TopologieToroidale : public Topologie {
public:
    int compterVoisinesVivantes(const Grille& grille, int x, int y) const override;
};
