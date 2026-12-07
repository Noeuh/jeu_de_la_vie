#pragma once

// Grille contient une Topologie et Topologie utilise Grille : on déclare juste
// la classe ici pour éviter une inclusion circulaire.
class Grille;

// Interface qui décide qui sont les voisines d'une cellule.
class Topologie {
public:
    virtual ~Topologie() = default;
    virtual int compterVoisinesVivantes(const Grille& grille, int x, int y) const = 0;
};
