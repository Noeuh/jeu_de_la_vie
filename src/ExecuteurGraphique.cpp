#include "ExecuteurGraphique.hpp"
#include <algorithm>
#include <string>

namespace {
constexpr int DELAI_MIN_MS = 10;
constexpr int DELAI_MAX_MS = 2000;
constexpr int PAS_DELAI_MS = 50;

// Taille de cellule adaptée pour que la fenêtre tienne à l'écran (entre 2 et 30 pixels).
int calculerTailleCellule(const Grille& g) {
    const int t = std::min(1200 / g.largeur(), 800 / g.hauteur());
    return std::clamp(t, 2, 30);
}
}  // namespace

ExecuteurGraphique::ExecuteurGraphique(Jeu& jeu, int delaiInitialMs)
    : jeu_(jeu),
      fenetre_(),
      afficheur_(calculerTailleCellule(jeu.grille())),
      delai_(sf::milliseconds(std::clamp(delaiInitialMs, DELAI_MIN_MS, DELAI_MAX_MS))),
      pause_(false) {}

void ExecuteurGraphique::lancer() {
    const Grille& g = jeu_.grille();
    const unsigned int largeurPx = static_cast<unsigned int>(g.largeur() * afficheur_.tailleCellule());
    const unsigned int hauteurPx = static_cast<unsigned int>(g.hauteur() * afficheur_.tailleCellule());
#if SFML_VERSION_MAJOR >= 3
    fenetre_.create(sf::VideoMode({largeurPx, hauteurPx}), "Jeu de la vie");
#else
    fenetre_.create(sf::VideoMode(largeurPx, hauteurPx), "Jeu de la vie");
#endif
    fenetre_.setFramerateLimit(60);

    sf::Clock horloge;
    sf::Time accumule = sf::Time::Zero;
    mettreAJourTitre();

    while (fenetre_.isOpen()) {
        gererEvenements();

        // Le temps s'accumule : la fenêtre reste réactive même avec un grand délai.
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

void ExecuteurGraphique::gererEvenements() {
#if SFML_VERSION_MAJOR >= 3
    while (const std::optional<sf::Event> evenement = fenetre_.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre_.close();
        } else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            traiterTouche(touche->code);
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
        case sf::Keyboard::Key::Up:     ajusterDelai(-PAS_DELAI_MS); break;
        case sf::Keyboard::Key::Down:   ajusterDelai(+PAS_DELAI_MS); break;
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
    // Le titre est en UTF-8 (accents) : on le convertit explicitement.
    fenetre_.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));
}
