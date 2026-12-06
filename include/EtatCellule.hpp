#pragma once

class Regle;

/**
 * Classe abstraite : état d'une cellule (pattern State).
 * Chaque état sait comment évoluer en consultant la règle (double dispatch).
 * Les états sont partagés (poids-mouche) : on les manipule par référence,
 * jamais par valeur (une copie ferait perdre le type réel : "slicing").
 */
class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    virtual bool estVivante() const = 0;
    virtual bool estObstacle() const { return false; }
    virtual const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const = 0;
    virtual char symbole() const = 0;

    // Les états sont uniques et partagés : interdit de les copier.
    EtatCellule(const EtatCellule&) = delete;
    EtatCellule& operator=(const EtatCellule&) = delete;

protected:
    EtatCellule() = default;
};
