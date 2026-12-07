#pragma once
#include <SFML/Graphics.hpp>
#include "AfficheurGrille.hpp"
#include "IExecuteur.hpp"
#include "Jeu.hpp"

// Mode graphique (SFML 2.6 et 3).
// Commandes : flèche haut / bas pour la vitesse, espace pour la pause, échap pour quitter.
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
    sf::Time delai_;  // durée entre deux itérations
    bool pause_;
};
