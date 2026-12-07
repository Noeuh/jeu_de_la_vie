#include "ExecuteurGraphique.hpp"
#include <algorithm>
#include <string>

namespace {
constexpr int DELAI_MIN_MS = 10;
constexpr int DELAI_MAX_MS = 2000;
constexpr int PAS_DELAI_MS = 50;  // variation du délai à chaque appui sur une flèche

// Taille d'une cellule pour que la fenêtre tienne dans environ 1200 x 800 pixels,
// entre 2 et 30 pixels par cellule.
int calculerTailleCellule(const Grille& g) {
    const int t = std::min(1200 / g.largeur(), 800 / g.hauteur());
    return std::clamp(t, 2, 30);  // clamp force la valeur à rester entre min et max
}
}  // namespace

ExecuteurGraphique::ExecuteurGraphique(Jeu& jeu, int delaiInitialMs)
    : jeu_(jeu),
      fenetre_(),  // la fenêtre est ouverte dans lancer()
      afficheur_(calculerTailleCellule(jeu.grille())),
      delai_(sf::milliseconds(std::clamp(delaiInitialMs, DELAI_MIN_MS, DELAI_MAX_MS))),
      pause_(false) {}

void ExecuteurGraphique::lancer() {
    const Grille& g = jeu_.grille();
    const unsigned int largeurPx = static_cast<unsigned int>(g.largeur() * afficheur_.tailleCellule());
    const unsigned int hauteurPx = static_cast<unsigned int>(g.hauteur() * afficheur_.tailleCellule());

    // la syntaxe de VideoMode change entre SFML 2 et 3
#if SFML_VERSION_MAJOR >= 3
    fenetre_.create(sf::VideoMode({largeurPx, hauteurPx}), "Jeu de la vie");
#else
    fenetre_.create(sf::VideoMode(largeurPx, hauteurPx), "Jeu de la vie");
#endif
    fenetre_.setFramerateLimit(60);

    sf::Clock horloge;
    sf::Time accumule = sf::Time::Zero;  // temps écoulé depuis la dernière itération
    mettreAJourTitre();

    while (fenetre_.isOpen()) {
        gererEvenements();

        // restart renvoie le temps écoulé depuis le dernier appel et remet le chrono à zéro.
        // On accumule ce temps et on fait une itération quand il dépasse le délai :
        // la fenêtre reste réactive, contrairement à un sleep.
        const sf::Time ecoule = horloge.restart();
        if (!pause_) {
            accumule += ecoule;
            if (accumule >= delai_) {
                jeu_.avancer();
                accumule = sf::Time::Zero;
                mettreAJourTitre();
            }
        }

        fenetre_.clear(sf::Color(15, 15, 20));
        afficheur_.dessiner(fenetre_, jeu_.grille());
        fenetre_.display();
    }
}

// La gestion des événements est différente en SFML 2 et 3.
void ExecuteurGraphique::gererEvenements() {
#if SFML_VERSION_MAJOR >= 3
    // pollEvent renvoie un optional : vide s'il n'y a plus d'événement
    while (const std::optional<sf::Event> evenement = fenetre_.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre_.close();
        } else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            traiterTouche(touche->code);  // getIf renvoie nullptr si ce n'est pas une touche
        }
    }
#else
    sf::Event evenement;
    while (fenetre_.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre_.close();
        } else if (evenement.type == sf::Event::KeyPressed) {
            traiterTouche(evenement.key.code);
        }
    }
#endif
}

void ExecuteurGraphique::traiterTouche(sf::Keyboard::Key touche) {
    switch (touche) {
        case sf::Keyboard::Key::Escape: fenetre_.close(); break;
        case sf::Keyboard::Key::Up:     ajusterDelai(-PAS_DELAI_MS); break;  // plus rapide
        case sf::Keyboard::Key::Down:   ajusterDelai(+PAS_DELAI_MS); break;  // plus lent
        case sf::Keyboard::Key::Space:  pause_ = !pause_; mettreAJourTitre(); break;
        default: break;
    }
}

void ExecuteurGraphique::ajusterDelai(int variationMs) {
    const int nouveau = delai_.asMilliseconds() + variationMs;
    delai_ = sf::milliseconds(std::clamp(nouveau, DELAI_MIN_MS, DELAI_MAX_MS));
    mettreAJourTitre();
}

void ExecuteurGraphique::mettreAJourTitre() {
    std::string titre = "Jeu de la vie - itération " + std::to_string(jeu_.iteration()) +
                        " - délai " + std::to_string(delai_.asMilliseconds()) + " ms";
    if (pause_) titre += " [PAUSE]";
    // conversion explicite depuis l'UTF-8 pour que les accents s'affichent bien sous Windows
    fenetre_.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));
}
