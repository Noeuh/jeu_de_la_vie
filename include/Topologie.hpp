#pragma once

class Grille;  // déclaration anticipée (Grille contient une Topologie)

/** Interface (pattern Strategy) : qui sont les voisines d'une cellule ? */
class Topologie {
public:
    virtual ~Topologie() = default;
    virtual int compterVoisinesVivantes(const Grille& grille, int x, int y) const = 0;
};
