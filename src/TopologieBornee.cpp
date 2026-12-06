#include "TopologieBornee.hpp"
#include "Grille.hpp"

int TopologieBornee::compterVoisinesVivantes(const Grille& grille, int x, int y) const {
    int total = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            const int nx = x + dx;
            const int ny = y + dy;
            if (nx < 0 || nx >= grille.largeur() || ny < 0 || ny >= grille.hauteur()) continue;
            if (grille.cellule(nx, ny).estVivante()) ++total;
        }
    }
    return total;
}
