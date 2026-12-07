#pragma once
#include "EtatCellule.hpp"

// Fournit les 4 états du programme. Ils sont créés une seule fois et partagés
// par toutes les cellules, ce qui évite un objet par cellule.
// Symboles des fichiers : 0 mort, 1 vivant, 2 obstacle mort, 3 obstacle vivant.
class FabriqueEtats {
public:
    // static : on les appelle sans créer d'objet (FabriqueEtats::vivant())
    static const EtatCellule& vivant();
    static const EtatCellule& mort();
    static const EtatCellule& obstacleVivant();
    static const EtatCellule& obstacleMort();

    // convertit un caractère de fichier en état, lance invalid_argument s'il est inconnu
    static const EtatCellule& depuisSymbole(char c);

    FabriqueEtats() = delete;  // classe non instanciable
};
