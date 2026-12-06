#pragma once

class EtatCellule;

/** Une cellule : un conteneur mince qui référence un état partagé. */
class Cellule {
public:
    Cellule();  // morte par défaut

    bool estVivante() const;
    const EtatCellule& etat() const;
    void definirEtat(const EtatCellule& e);

private:
    const EtatCellule* etat_;  // non propriétaire : l'état appartient à FabriqueEtats
};
