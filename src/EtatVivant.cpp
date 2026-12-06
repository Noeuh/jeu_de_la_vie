#include "EtatVivant.hpp"
#include "FabriqueEtats.hpp"
#include "Regle.hpp"

bool EtatVivant::estVivante() const { return true; }

const EtatCellule& EtatVivant::evoluer(const Regle& regle, int nbVoisinesVivantes) const {
    return regle.seraVivante(true, nbVoisinesVivantes) ? FabriqueEtats::vivant()
                                                       : FabriqueEtats::mort();
}

char EtatVivant::symbole() const { return '1'; }
