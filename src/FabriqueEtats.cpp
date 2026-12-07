#include "FabriqueEtats.hpp"
#include <stdexcept>
#include <string>
#include "EtatMort.hpp"
#include "EtatObstacle.hpp"
#include "EtatVivant.hpp"

// Une variable static locale est créée au premier appel puis réutilisée :
// il n'y a donc qu'un seul objet de chaque état.
const EtatCellule& FabriqueEtats::vivant() {
    static const EtatVivant etat;
    return etat;
}

const EtatCellule& FabriqueEtats::mort() {
    static const EtatMort etat;
    return etat;
}

const EtatCellule& FabriqueEtats::obstacleVivant() {
    static const EtatObstacle etat(true);
    return etat;
}

const EtatCellule& FabriqueEtats::obstacleMort() {
    static const EtatObstacle etat(false);
    return etat;
}

const EtatCellule& FabriqueEtats::depuisSymbole(char c) {
    switch (c) {
        case '0': return mort();
        case '1': return vivant();
        case '2': return obstacleMort();
        case '3': return obstacleVivant();
        default:
            // le lecteur de fichier attrape cette exception et ajoute la position
            throw std::invalid_argument(std::string("symbole de cellule inconnu : '") + c + "'");
    }
}
