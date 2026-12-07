#pragma once

class EtatCellule;

// Une case de la grille : elle retient son état courant.
class Cellule {
public:
    Cellule();  // morte par défaut

    bool estVivante() const;
    const EtatCellule& etat() const;
    void definirEtat(const EtatCellule& e);

private:
    // pointeur vers un état partagé : la cellule ne le possède pas, elle ne le détruit pas
    const EtatCellule* etat_;
};
