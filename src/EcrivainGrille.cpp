#include "EcrivainGrille.hpp"
#include <fstream>
#include "EtatCellule.hpp"
#include "ExceptionFichierGrille.hpp"

void EcrivainGrille::ecrire(const Grille& grille, const std::string& chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ExceptionFichierGrille("impossible d'écrire le fichier : " + chemin);
    }
    ecrire(grille, fichier);
    if (!fichier) {
        throw ExceptionFichierGrille("erreur pendant l'écriture de : " + chemin);
    }
}

void EcrivainGrille::ecrire(const Grille& grille, std::ostream& flux) {
    flux << grille.hauteur() << ' ' << grille.largeur() << '\n';
    for (int y = 0; y < grille.hauteur(); ++y) {
        for (int x = 0; x < grille.largeur(); ++x) {
            if (x > 0) flux << ' ';
            flux << grille.cellule(x, y).etat().symbole();
        }
        flux << '\n';
    }
}
