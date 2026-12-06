#pragma once
#include <SFML/Graphics.hpp>
#include "AfficheurGrille.hpp"
#include "IExecuteur.hpp"
#include "Jeu.hpp"

/**
 * Mode graphique (compatible SFML 2.6 et SFML 3). Commandes :
 *   Flèche haut / bas : accélérer / ralentir
 *   Espace            : pause
 *   Echap             : quitter
 */
class ExecuteurGraphique : public IExecuteur {
public:
    ExecuteurGraphique(Jeu& jeu, int delaiInitialMs);
    void lancer() override;

private:
    void gererEvenements();
    void traiterTouche(sf::Keyboard::Key touche);
    void ajusterDelai(int variationMs);
    void mettreAJourTitre();

    Jeu& jeu_;
    sf::RenderWindow fenetre_;
    AfficheurGrille afficheur_;
    sf::Time delai_;
    bool pause_;
};
