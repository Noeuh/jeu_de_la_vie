#include "AfficheurGrille.hpp"
#include "EtatCellule.hpp"

AfficheurGrille::AfficheurGrille(int tailleCellule) : tailleCellule_(tailleCellule) {}

void AfficheurGrille::dessiner(sf::RenderTarget& cible, const Grille& grille) const {
    // Un seul tableau de sommets : beaucoup plus rapide qu'un draw() par cellule.
    // Deux triangles par cellule (sf::Quads n'existe plus en SFML 3).
    sf::VertexArray triangles(sf::PrimitiveType::Triangles);
    const float cote = static_cast<float>(tailleCellule_) - 1.0f;

    for (int y = 0; y < grille.hauteur(); ++y) {
        for (int x = 0; x < grille.largeur(); ++x) {
            const EtatCellule& etat = grille.cellule(x, y).etat();
            sf::Color couleur;
            if (etat.estObstacle()) {
                couleur = etat.estVivante() ? sf::Color(230, 140, 30) : sf::Color(90, 90, 110);
            } else if (etat.estVivante()) {
                couleur = sf::Color::White;
            } else {
                continue;  // les cellules mortes ne sont pas dessinées (fond noir)
            }
            const float px = static_cast<float>(x * tailleCellule_);
            const float py = static_cast<float>(y * tailleCellule_);
            const sf::Vertex hautGauche{sf::Vector2f(px, py), couleur};
            const sf::Vertex hautDroit{sf::Vector2f(px + cote, py), couleur};
            const sf::Vertex basDroit{sf::Vector2f(px + cote, py + cote), couleur};
            const sf::Vertex basGauche{sf::Vector2f(px, py + cote), couleur};
            triangles.append(hautGauche);
            triangles.append(hautDroit);
            triangles.append(basDroit);
            triangles.append(hautGauche);
            triangles.append(basDroit);
            triangles.append(basGauche);
        }
    }
    cible.draw(triangles);
}
