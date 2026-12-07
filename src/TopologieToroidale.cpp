#include "TopologieToroidale.hpp"
#include "Grille.hpp"

int TopologieToroidale::compterVoisinesVivantes(const Grille& grille, int x, int y) const {
    const int l = grille.largeur();
    const int h = grille.hauteur();
    int total = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;

            // le modulo ramène la coordonnée dans la grille : après la dernière colonne
            // on retombe sur la colonne 0. Le "+ l" évite un résultat négatif
            // (en C++, -1 % 5 vaut -1 et pas 4).
            const int nx = (x + dx + l) % l;
            const int ny = (y + dy + h) % h;

            // sur une très petite grille on peut retomber sur la cellule elle-même
            if (nx == x && ny == y) continue;

            if (grille.cellule(nx, ny).estVivante()) ++total;
        }
    }
    return total;
}
