#include "RegleConway.hpp"

bool RegleConway::seraVivante(bool estVivante, int nbVoisinesVivantes) const {
    if (estVivante) {
        return nbVoisinesVivantes == 2 || nbVoisinesVivantes == 3;  // survie
    }
    return nbVoisinesVivantes == 3;  // naissance
}
