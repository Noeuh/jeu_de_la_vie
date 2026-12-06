#include "TestsJeu.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include "EcrivainGrille.hpp"
#include "EtatCellule.hpp"
#include "ExceptionFichierGrille.hpp"
#include "Jeu.hpp"
#include "LecteurGrille.hpp"
#include "RegleConway.hpp"
#include "TopologieToroidale.hpp"

bool verifierGrilleApres(const Grille& initiale, const Grille& attendue,
                         int n, std::unique_ptr<Regle> regle) {
    Jeu jeu(initiale, std::move(regle));
    for (int i = 0; i < n; ++i) {
        jeu.avancer();  // on force n itérations, même si la grille est stable
    }
    return jeu.grille().estEgale(attendue);
}

namespace {

Grille depuisTexte(const std::string& texte,
                   std::shared_ptr<const Topologie> topologie = nullptr) {
    std::istringstream flux(texte);
    return LecteurGrille::lire(flux, std::move(topologie));
}

int echecs = 0;

void rapport(const std::string& nom, bool ok) {
    std::cout << (ok ? "[ OK ] " : "[FAIL] ") << nom << '\n';
    if (!ok) ++echecs;
}

std::unique_ptr<Regle> conway() { return std::make_unique<RegleConway>(); }

void testBlocStable() {
    const std::string bloc =
        "4 4\n"
        "0 0 0 0\n"
        "0 1 1 0\n"
        "0 1 1 0\n"
        "0 0 0 0\n";
    rapport("Bloc 2x2 : stable après 10 itérations",
            verifierGrilleApres(depuisTexte(bloc), depuisTexte(bloc), 10, conway()));
}

void testClignotant() {
    const std::string horizontal =
        "5 5\n"
        "0 0 0 0 0\n"
        "0 0 0 0 0\n"
        "0 1 1 1 0\n"
        "0 0 0 0 0\n"
        "0 0 0 0 0\n";
    const std::string vertical =
        "5 5\n"
        "0 0 0 0 0\n"
        "0 0 1 0 0\n"
        "0 0 1 0 0\n"
        "0 0 1 0 0\n"
        "0 0 0 0 0\n";
    rapport("Clignotant : horizontal -> vertical après 1 itération",
            verifierGrilleApres(depuisTexte(horizontal), depuisTexte(vertical), 1, conway()));
    rapport("Clignotant : période 2 (retour après 2 itérations)",
            verifierGrilleApres(depuisTexte(horizontal), depuisTexte(horizontal), 2, conway()));
}

void testPlaneurBorne() {
    // Exemple de l'énoncé : après 1 itération, résultat calculé à la main.
    const std::string depart =
        "5 10\n"
        "0 0 1 0 0 0 0 0 0 0\n"
        "0 0 0 1 0 0 0 0 0 0\n"
        "0 1 1 1 0 0 0 0 0 0\n"
        "0 0 0 0 0 0 0 0 0 0\n"
        "0 0 0 0 0 0 0 0 0 0\n";
    const std::string apres1 =
        "5 10\n"
        "0 0 0 0 0 0 0 0 0 0\n"
        "0 1 0 1 0 0 0 0 0 0\n"
        "0 0 1 1 0 0 0 0 0 0\n"
        "0 0 1 0 0 0 0 0 0 0\n"
        "0 0 0 0 0 0 0 0 0 0\n";
    rapport("Planeur (énoncé) : grille attendue après 1 itération",
            verifierGrilleApres(depuisTexte(depart), depuisTexte(apres1), 1, conway()));
}

void testPlaneurTorique() {
    const std::string depart =
        "6 6\n"
        "0 1 0 0 0 0\n"
        "0 0 1 0 0 0\n"
        "1 1 1 0 0 0\n"
        "0 0 0 0 0 0\n"
        "0 0 0 0 0 0\n"
        "0 0 0 0 0 0\n";
    const std::string apres4 =
        "6 6\n"
        "0 0 0 0 0 0\n"
        "0 0 1 0 0 0\n"
        "0 0 0 1 0 0\n"
        "0 1 1 1 0 0\n"
        "0 0 0 0 0 0\n"
        "0 0 0 0 0 0\n";
    auto torique = std::make_shared<TopologieToroidale>();
    rapport("Planeur torique : décalé d'une case après 4 itérations",
            verifierGrilleApres(depuisTexte(depart, torique), depuisTexte(apres4, torique), 4, conway()));
    rapport("Planeur torique : retour au départ après 24 itérations (6x6)",
            verifierGrilleApres(depuisTexte(depart, torique), depuisTexte(depart, torique), 24, conway()));
}

void testObstacles() {
    // 2 = obstacle mort, 3 = obstacle vivant.
    // Au centre : un obstacle mort entouré de 3 voisines vivantes (naîtrait sans obstacle).
    // En haut à gauche : un obstacle vivant isolé (mourrait sans obstacle).
    const std::string texte =
        "5 5\n"
        "3 0 0 0 0\n"
        "0 0 1 0 0\n"
        "0 1 2 1 0\n"
        "0 0 0 0 0\n"
        "0 0 0 0 0\n";
    Jeu jeu(depuisTexte(texte), conway());
    jeu.avancer();
    jeu.avancer();
    const Grille& g = jeu.grille();
    rapport("Obstacle mort : ne devient jamais vivant",
            g.cellule(2, 2).etat().estObstacle() && !g.cellule(2, 2).estVivante());
    rapport("Obstacle vivant : ne meurt jamais",
            g.cellule(0, 0).etat().estObstacle() && g.cellule(0, 0).estVivante());
}

void testStabilite() {
    Jeu jeu(depuisTexte("4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n"), conway());
    rapport("Jeu::avancer() renvoie false sur une grille stable", !jeu.avancer());
    Jeu clignotant(depuisTexte("3 3\n0 0 0\n1 1 1\n0 0 0\n"), conway());
    rapport("Jeu::avancer() renvoie true sur une grille qui évolue", clignotant.avancer());
}

void testLectureEcriture() {
    const std::string texte = "2 3\n1 0 1\n0 3 2\n";
    std::ostringstream sortie;
    EcrivainGrille::ecrire(depuisTexte(texte), sortie);
    rapport("Lecture puis écriture : le fichier est reproduit à l'identique", sortie.str() == texte);
}

bool leve(const std::string& texte) {
    try {
        depuisTexte(texte);
    } catch (const ExceptionFichierGrille&) {
        return true;
    }
    return false;
}

void testRobustesse() {
    rapport("Fichier vide -> exception", leve(""));
    rapport("Dimensions négatives -> exception", leve("-2 3\n0 0 0\n"));
    rapport("Matrice incomplète -> exception", leve("2 2\n0 1\n0\n"));
    rapport("Symbole inconnu -> exception", leve("1 2\n0 7\n"));
    rapport("Valeur à plusieurs caractères -> exception", leve("1 2\n0 11\n"));
    rapport("Données en trop -> exception", leve("1 2\n0 1\n1\n"));
    bool absent = false;
    try {
        LecteurGrille::lire("fichier_qui_n_existe_pas.txt");
    } catch (const ExceptionFichierGrille&) {
        absent = true;
    }
    rapport("Fichier inexistant -> exception", absent);
}

}  // namespace

int lancerTousLesTests() {
    echecs = 0;
    testBlocStable();
    testClignotant();
    testPlaneurBorne();
    testPlaneurTorique();
    testObstacles();
    testStabilite();
    testLectureEcriture();
    testRobustesse();
    std::cout << (echecs == 0 ? "\nTous les tests passent.\n"
                              : "\n" + std::to_string(echecs) + " test(s) en échec.\n");
    return echecs;
}
