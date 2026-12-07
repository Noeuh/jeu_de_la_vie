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
    // on revérifie après l'écriture (disque plein par exemple)
    if (!fichier) {
        throw ExceptionFichierGrille("erreur pendant l'écriture de : " + chemin);
    }
}

void EcrivainGrille::ecrire(const Grille& grille, std::ostream& flux) {
    flux << grille.hauteur() << ' ' << grille.largeur() << '\n';
    for (int y = 0; y < grille.hauteur(); ++y) {
        for (int x = 0; x < grille.largeur(); ++x) {
            if (x > 0) flux << ' ';  // espace entre les symboles, pas avant le premier
            flux << grille.cellule(x, y).etat().symbole();
        }
        flux << '\n';
    }
}
