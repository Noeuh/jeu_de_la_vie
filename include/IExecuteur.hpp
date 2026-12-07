#pragma once

// Interface commune aux modes console et graphique.
class IExecuteur {
public:
    virtual ~IExecuteur() = default;
    virtual void lancer() = 0;
};
