#include "RegleConway.hpp"

bool RegleConway::seraVivante(bool estVivante, int nbVoisinesVivantes) const {
    if (estVivante) {
        return nbVoisinesVivantes == 2 || nbVoisinesVivantes == 3;
    }
    return nbVoisinesVivantes == 3;
}
