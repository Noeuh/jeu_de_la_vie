#pragma once
#include <string>
#include "IExecuteur.hpp"
#include "Jeu.hpp"

/** Mode console : écrit un fichier par itération dans dossierSortie. */
class ExecuteurConsole : public IExecuteur {
public:
    ExecuteurConsole(Jeu& jeu, std::string dossierSortie, int nbIterations);
    void lancer() override;

private:
    Jeu& jeu_;
    std::string dossierSortie_;
    int nbIterations_;
};
