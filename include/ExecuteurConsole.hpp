#pragma once
#include <string>
#include "IExecuteur.hpp"
#include "Jeu.hpp"

// Mode console : écrit la grille de chaque itération dans un fichier.
class ExecuteurConsole : public IExecuteur {
public:
    ExecuteurConsole(Jeu& jeu, std::string dossierSortie, int nbIterations);
    void lancer() override;

private:
    Jeu& jeu_;  // référence vers le jeu créé dans main
    std::string dossierSortie_;
    int nbIterations_;
};
