#pragma once

class Regle;

// Classe mère des états d'une cellule (vivant, mort, obstacle).
class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    // "= 0" : méthode abstraite, chaque classe fille doit la définir
    virtual bool estVivante() const = 0;

    // faux par défaut, seul l'obstacle la redéfinit
    virtual bool estObstacle() const { return false; }

    // renvoie l'état de la cellule à l'itération suivante.
    // Renvoyé par référence : une copie perdrait le type réel de l'état.
    virtual const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const = 0;

    // caractère utilisé dans les fichiers
    virtual char symbole() const = 0;

    // les états sont partagés entre les cellules, on interdit la copie
    EtatCellule(const EtatCellule&) = delete;
    EtatCellule& operator=(const EtatCellule&) = delete;

protected:
    EtatCellule() = default;  // seules les classes filles peuvent le construire
};
