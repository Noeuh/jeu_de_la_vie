#pragma once
#include <istream>
#include <memory>
#include <string>
#include "Grille.hpp"

/**
 * Lit une grille. Format : "hauteur largeur" puis hauteur lignes de largeur symboles.
 * Lance ExceptionFichierGrille si le fichier est absent ou invalide.
 */
class LecteurGrille {
public:
    static Grille lire(const std::string& chemin,
                       std::shared_ptr<const Topologie> topologie = nullptr);

    static Grille lire(std::istream& flux,
                       std::shared_ptr<const Topologie> topologie = nullptr);

    LecteurGrille() = delete;
};
