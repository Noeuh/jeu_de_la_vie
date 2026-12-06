#include "LecteurGrille.hpp"
#include <fstream>
#include <stdexcept>
#include <string>
#include "EtatCellule.hpp"
#include "ExceptionFichierGrille.hpp"
#include "FabriqueEtats.hpp"

namespace {
constexpr int DIMENSION_MAX = 10000;
}

Grille LecteurGrille::lire(const std::string& chemin, std::shared_ptr<const Topologie> topologie) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ExceptionFichierGrille("impossible d'ouvrir le fichier : " + chemin);
    }
    return lire(fichier, std::move(topologie));
}

Grille LecteurGrille::lire(std::istream& flux, std::shared_ptr<const Topologie> topologie) {
    int hauteur = 0;
    int largeur = 0;
    if (!(flux >> hauteur >> largeur)) {
        throw ExceptionFichierGrille("première ligne invalide : attendu \"hauteur largeur\"");
    }
    if (hauteur <= 0 || largeur <= 0 || hauteur > DIMENSION_MAX || largeur > DIMENSION_MAX) {
        throw ExceptionFichierGrille("dimensions invalides : " + std::to_string(hauteur) + " x " +
                                     std::to_string(largeur));
    }

    Grille grille(largeur, hauteur, std::move(topologie));
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            std::string jeton;
            const std::string position =
                "ligne " + std::to_string(y + 1) + ", colonne " + std::to_string(x + 1);
            if (!(flux >> jeton)) {
                throw ExceptionFichierGrille("matrice incomplète : valeur manquante (" + position + ")");
            }
            if (jeton.size() != 1) {
                throw ExceptionFichierGrille("valeur invalide \"" + jeton + "\" (" + position + ")");
            }
            try {
                grille.cellule(x, y).definirEtat(FabriqueEtats::depuisSymbole(jeton[0]));
            } catch (const std::invalid_argument& e) {
                throw ExceptionFichierGrille(std::string(e.what()) + " (" + position + ")");
            }
        }
    }

    std::string reste;
    if (flux >> reste) {
        throw ExceptionFichierGrille("données en trop après la matrice");
    }
    return grille;
}
