#include "EtatMort.hpp"
#include "FabriqueEtats.hpp"
#include "Regle.hpp"

bool EtatMort::estVivante() const { return false; }

// Même chose que pour une cellule vivante, mais on passe false à la règle.
const EtatCellule& EtatMort::evoluer(const Regle& regle, int nbVoisinesVivantes) const {
    return regle.seraVivante(false, nbVoisinesVivantes) ? FabriqueEtats::vivant()
                                                        : FabriqueEtats::mort();
}

char EtatMort::symbole() const { return '0'; }
