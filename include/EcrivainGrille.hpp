#pragma once
#include <ostream>
#include <string>
#include "Grille.hpp"

/** Écrit une grille dans le même format que celui lu par LecteurGrille. */
class EcrivainGrille {
public:
    static void ecrire(const Grille& grille, const std::string& chemin);
    static void ecrire(const Grille& grille, std::ostream& flux);

    EcrivainGrille() = delete;
};
