#include "TopologieBornee.hpp"
#include "Grille.hpp"

int TopologieBornee::compterVoisinesVivantes(const Grille& grille, int x, int y) const {
    int total = 0;
    // dx et dy valent -1, 0 ou 1 : on parcourt les 8 cases autour de (x, y)
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;  // la cellule elle-même

            const int nx = x + dx;
            const int ny = y + dy;

            // hors de la grille : pas de voisine
            if (nx < 0 || nx >= grille.largeur() || ny < 0 || ny >= grille.hauteur()) continue;

            if (grille.cellule(nx, ny).estVivante()) ++total;
        }
    }
    return total;
}
