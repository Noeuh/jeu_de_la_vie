#include "EtatVivant.hpp"
#include "FabriqueEtats.hpp"
#include "Regle.hpp"

bool EtatVivant::estVivante() const { return true; }

// On demande à la règle si la cellule reste vivante.
// condition ? a : b  vaut a si la condition est vraie, b sinon.
const EtatCellule& EtatVivant::evoluer(const Regle& regle, int nbVoisinesVivantes) const {
    return regle.seraVivante(true, nbVoisinesVivantes) ? FabriqueEtats::vivant()
                                                       : FabriqueEtats::mort();
}

char EtatVivant::symbole() const { return '1'; }
