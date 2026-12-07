#pragma once
#include <istream>
#include <memory>
#include <string>
#include "Grille.hpp"

// Lit une grille : première ligne "hauteur largeur", puis la matrice de symboles.
// Lance ExceptionFichierGrille si le fichier est absent ou invalide.
class LecteurGrille {
public:
    static Grille lire(const std::string& chemin,
                       std::shared_ptr<const Topologie> topologie = nullptr);

    // lit dans un flux quelconque (fichier ou texte en mémoire, utile pour les tests)
    static Grille lire(std::istream& flux,
                       std::shared_ptr<const Topologie> topologie = nullptr);

    LecteurGrille() = delete;
};
