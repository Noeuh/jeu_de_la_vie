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

bool verifierGrilleApres(const Grille &initiale, const Grille &attendue,
                         int n, std::unique_ptr<Regle> regle)
{
    Jeu jeu(initiale, std::move(regle));
    for (int i = 0; i < n; ++i)
    {
        jeu.avancer(); // on fait n itérations même si la grille devient stable
    }
    return jeu.grille().estEgale(attendue);
}

namespace
{

    // Construit une grille à partir d'un texte, pour écrire les tests sans fichier.
    Grille depuisTexte(const std::string &texte,
                       std::shared_ptr<const Topologie> topologie = nullptr)
    {
        std::istringstream flux(texte);
        return LecteurGrille::lire(flux, std::move(topologie));
    }

    int echecs = 0;

    void rapport(const std::string &nom, bool ok)
    {
        std::cout << (ok ? "[ OK ] " : "[FAIL] ") << nom << '\n';
        if (!ok)
            ++echecs;
    }

    std::unique_ptr<Regle> conway() { return std::make_unique<RegleConway>(); }

    // Le bloc 2x2 ne change jamais.
    void testBlocStable()
    {
        // des chaînes écrites les unes sous les autres sont collées par le compilateur
        const std::string bloc =
            "4 4\n"
            "0 0 0 0\n"
            "0 1 1 0\n"
            "0 1 1 0\n"
            "0 0 0 0\n";
        rapport("Bloc 2x2 : stable apres 10 iterations",
                verifierGrilleApres(depuisTexte(bloc), depuisTexte(bloc), 10, conway()));
    }

    // Le clignotant alterne entre horizontal et vertical.
    void testClignotant()
    {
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
        rapport("Clignotant : horizontal -> vertical apres 1 iteration",
                verifierGrilleApres(depuisTexte(horizontal), depuisTexte(vertical), 1, conway()));
        rapport("Clignotant : periode 2 (retour apres 2 iterations)",
                verifierGrilleApres(depuisTexte(horizontal), depuisTexte(horizontal), 2, conway()));
    }

    // Planeur de l'énoncé, résultat après 1 itération calculé à la main.
    void testPlaneurBorne()
    {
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
        rapport("Planeur (enonce) : grille attendue apres 1 iteration",
                verifierGrilleApres(depuisTexte(depart), depuisTexte(apres1), 1, conway()));
    }

    // Sur une grille torique, le planeur traverse les bords et revient à sa place.
    void testPlaneurTorique()
    {
        const std::string depart =
            "6 6\n"
            "0 1 0 0 0 0\n"
            "0 0 1 0 0 0\n"
            "1 1 1 0 1 0\n" // ajout d'un 1 en plus pour vérification de l'erreur
            "0 0 0 0 0 0\n"
            "0 0 0 0 0 0\n"
            "0 0 0 0 0 0\n";
        // le planeur avance d'une case en diagonale toutes les 4 itérations
        const std::string apres4 =
            "6 6\n"
            "0 0 0 0 0 0\n"
            "0 0 1 0 0 0\n"
            "0 0 0 1 0 0\n"
            "0 1 1 1 0 0\n"
            "0 0 0 0 0 0\n"
            "0 0 0 0 0 0\n";
        auto torique = std::make_shared<TopologieToroidale>();
        rapport("Planeur torique : decale d'une case apres 4 iterations",
                verifierGrilleApres(depuisTexte(depart, torique), depuisTexte(apres4, torique), 4, conway()));
        // 6 cases à parcourir, 4 itérations par case : 24 itérations pour faire le tour
        rapport("Planeur torique : retour au depart apres 24 iterations (6x6)",
                verifierGrilleApres(depuisTexte(depart, torique), depuisTexte(depart, torique), 24, conway()));
    }

    // Un obstacle ne change jamais d'état.
    void testObstacles()
    {
        // 2 = obstacle mort, 3 = obstacle vivant.
        // Au centre, l'obstacle mort a 3 voisines vivantes (une cellule normale naîtrait).
        // En haut à gauche, l'obstacle vivant est isolé (une cellule normale mourrait).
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
        const Grille &g = jeu.grille();
        rapport("Obstacle mort : ne devient jamais vivant",
                g.cellule(2, 2).etat().estObstacle() && !g.cellule(2, 2).estVivante());
        rapport("Obstacle vivant : ne meurt jamais",
                g.cellule(0, 0).etat().estObstacle() && g.cellule(0, 0).estVivante());
    }

    void testStabilite()
    {
        Jeu jeu(depuisTexte("4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n"), conway());
        rapport("Jeu::avancer() renvoie false sur une grille stable", !jeu.avancer());
        Jeu clignotant(depuisTexte("3 3\n0 0 0\n1 1 1\n0 0 0\n"), conway());
        rapport("Jeu::avancer() renvoie true sur une grille qui evolue", clignotant.avancer());
    }

    // On lit un texte puis on le réécrit : on doit retrouver le même texte.
    void testLectureEcriture()
    {
        const std::string texte = "2 3\n1 0 1\n0 3 2\n";
        std::ostringstream sortie;
        EcrivainGrille::ecrire(depuisTexte(texte), sortie);
        rapport("Lecture puis ecriture : le fichier est reproduit a l'identique", sortie.str() == texte);
    }

    // Vrai si la lecture de ce texte lance bien une ExceptionFichierGrille.
    bool leve(const std::string &texte)
    {
        try
        {
            depuisTexte(texte);
        }
        catch (const ExceptionFichierGrille &)
        {
            return true;
        }
        return false;
    }

    // Un fichier invalide doit donner une erreur claire, jamais un plantage.
    void testRobustesse()
    {
        rapport("Fichier vide -> exception", leve(""));
        rapport("Dimensions negatives -> exception", leve("-2 3\n0 0 0\n"));
        rapport("Matrice incomplete -> exception", leve("2 2\n0 1\n0\n"));
        rapport("Symbole inconnu -> exception", leve("1 2\n0 7\n"));
        rapport("Valeur a plusieurs caracteres -> exception", leve("1 2\n0 11\n"));
        rapport("Donnees en trop -> exception", leve("1 2\n0 1\n1\n"));
        bool absent = false;
        try
        {
            LecteurGrille::lire("fichier_qui_n_existe_pas.txt");
        }
        catch (const ExceptionFichierGrille &)
        {
            absent = true;
        }
        rapport("Fichier inexistant -> exception", absent);
    }

} // namespace

int lancerTousLesTests()
{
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
                              : "\n" + std::to_string(echecs) + " test(s) en echec.\n");
    return echecs;
}
