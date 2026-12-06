#pragma once

/** Interface : un mode de fonctionnement (console ou graphique). */
class IExecuteur {
public:
    virtual ~IExecuteur() = default;
    virtual void lancer() = 0;
};
