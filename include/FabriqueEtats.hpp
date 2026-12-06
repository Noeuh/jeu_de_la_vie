#pragma once
#include "EtatCellule.hpp"

/**
 * Fabrique + poids-mouche : il n'existe que 4 objets d'état dans tout
 * le programme. Les états sont immuables, donc partageables sans risque
 * (y compris entre threads).
 *
 * Symboles du fichier : 0 mort, 1 vivant, 2 obstacle mort, 3 obstacle vivant.
 */
class FabriqueEtats {
public:
    static const EtatCellule& vivant();
    static const EtatCellule& mort();
    static const EtatCellule& obstacleVivant();
    static const EtatCellule& obstacleMort();

    /** Lance std::invalid_argument si le symbole est inconnu. */
    static const EtatCellule& depuisSymbole(char c);

    FabriqueEtats() = delete;
};
