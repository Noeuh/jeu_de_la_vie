#include "LecteurGrille.hpp"
#include <fstream>
#include <stdexcept>
#include <string>
#include "EtatCellule.hpp"
#include "ExceptionFichierGrille.hpp"
#include "FabriqueEtats.hpp"

// visible uniquement dans ce fichier
namespace {
constexpr int DIMENSION_MAX = 10000;  // au-delà, on considère le fichier invalide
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

    // ">>" lit une valeur en sautant les espaces, et échoue si ce n'est pas un nombre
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
            // position dans le message d'erreur (on compte à partir de 1)
            const std::string position =
                "ligne " + std::to_string(y + 1) + ", colonne " + std::to_string(x + 1);

            if (!(flux >> jeton)) {
                throw ExceptionFichierGrille("matrice incomplète : valeur manquante (" + position + ")");
            }
            // une cellule = un seul caractère
            if (jeton.size() != 1) {
                throw ExceptionFichierGrille("valeur invalide \"" + jeton + "\" (" + position + ")");
            }
            // on transforme l'erreur de la fabrique en erreur de fichier, avec la position
            try {
                grille.cellule(x, y).definirEtat(FabriqueEtats::depuisSymbole(jeton[0]));
            } catch (const std::invalid_argument& e) {
                throw ExceptionFichierGrille(std::string(e.what()) + " (" + position + ")");
            }
        }
    }

    // il ne doit rien rester après la matrice
    std::string reste;
    if (flux >> reste) {
        throw ExceptionFichierGrille("données en trop après la matrice");
    }
    return grille;
}
