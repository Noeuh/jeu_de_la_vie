#include "TopologieToroidale.hpp"
#include "Grille.hpp"

int TopologieToroidale::compterVoisinesVivantes(const Grille& grille, int x, int y) const {
    const int l = grille.largeur();
    const int h = grille.hauteur();
    int total = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            const int nx = (x + dx + l) % l;
            const int ny = (y + dy + h) % h;
            if (nx == x && ny == y) continue;  // petite grille : on ne se compte pas soi-même
            if (grille.cellule(nx, ny).estVivante()) ++total;
        }
    }
    return total;
}
