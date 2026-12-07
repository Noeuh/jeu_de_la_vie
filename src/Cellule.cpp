#include "Cellule.hpp"
#include "EtatCellule.hpp"
#include "FabriqueEtats.hpp"

// &x donne l'adresse de x : la cellule pointe vers l'état mort partagé
Cellule::Cellule() : etat_(&FabriqueEtats::mort()) {}

// p->f() appelle f sur l'objet pointé par p
bool Cellule::estVivante() const { return etat_->estVivante(); }

// *p est l'objet pointé par p
const EtatCellule& Cellule::etat() const { return *etat_; }

void Cellule::definirEtat(const EtatCellule& e) { etat_ = &e; }
