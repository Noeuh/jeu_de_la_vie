#include "Cellule.hpp"
#include "EtatCellule.hpp"
#include "FabriqueEtats.hpp"

Cellule::Cellule() : etat_(&FabriqueEtats::mort()) {}

bool Cellule::estVivante() const { return etat_->estVivante(); }

const EtatCellule& Cellule::etat() const { return *etat_; }

void Cellule::definirEtat(const EtatCellule& e) { etat_ = &e; }
