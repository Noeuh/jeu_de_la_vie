#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

#include "ExceptionFichierGrille.hpp"
#include "ExecuteurConsole.hpp"
#include "IExecuteur.hpp"
#include "Jeu.hpp"
#include "LecteurGrille.hpp"
#include "RegleConway.hpp"
#include "TestsJeu.hpp"
#include "TopologieBornee.hpp"
#include "TopologieToroidale.hpp"

// SANS_SFML est défini par "make sans-gui" : on n'inclut alors pas la partie graphique
#ifndef SANS_SFML
#include "ExecuteurGraphique.hpp"
#endif

namespace
{

    void afficherAide(const char *programme)
    {
        std::cout << "Usage : " << programme << " <fichier> [options]\n"
                                                "        "
                  << programme << " --tests\n\n"
                                  "Options :\n"
                                  "  --console N    mode console : ecrit N iterations dans <fichier>_out/\n"
                                  "  --torique      grille torique (les bords sont adjacents)\n"
                                  "  --delai MS     delai initial entre deux iterations (mode graphique, defaut 200)\n"
                                  "  --tests        execute les tests unitaires\n"
                                  "Sans --console, le mode graphique est lance.\n";
    }

    // Regroupe les options de la ligne de commande
    struct Options
    {
        std::string fichier;
        bool console = false;
        int nbIterations = 0;
        bool torique = false;
        int delaiMs = 200;
        bool tests = false;
        bool aide = false;
    };

    // Lit l'entier qui suit une option (le 10 dans "--console 10").
    // i est une référence : la fonction fait avancer l'indice dans argv.
    int lireEntier(int argc, char **argv, int &i, const std::string &option)
    {
        if (i + 1 >= argc)
            throw std::invalid_argument("l'option " + option + " attend une valeur");
        const std::string valeur = argv[++i];
        try
        {
            std::size_t pos = 0;
            const int n = std::stoi(valeur, &pos); // pos : nombre de caractères convertis
            // refuse "12abc" (tout n'est pas converti) et les valeurs <= 0
            if (pos != valeur.size() || n <= 0)
                throw std::invalid_argument("");
            return n;
        }
        catch (const std::exception &)
        {
            throw std::invalid_argument("valeur invalide pour " + option + " : " + valeur);
        }
    }

    // argc : nombre d'arguments, argv : les arguments (argv[0] est le nom du programme)
    Options analyserArguments(int argc, char **argv)
    {
        Options o;
        for (int i = 1; i < argc; ++i)
        {
            const std::string arg = argv[i];
            if (arg == "--console")
            {
                o.console = true;
                o.nbIterations = lireEntier(argc, argv, i, arg);
            }
            else if (arg == "--torique")
            {
                o.torique = true;
            }
            else if (arg == "--delai")
            {
                o.delaiMs = lireEntier(argc, argv, i, arg);
            }
            else if (arg == "--tests")
            {
                o.tests = true;
            }
            else if (arg == "--aide" || arg == "-h")
            {
                o.aide = true;
            }
            else if (!arg.empty() && arg[0] == '-')
            {
                throw std::invalid_argument("option inconnue : " + arg);
            }
            else if (o.fichier.empty())
            {
                o.fichier = arg;
            }
            else
            {
                throw std::invalid_argument("un seul fichier attendu");
            }
        }
        return o;
    }

} // namespace

int main(int argc, char **argv)
{
    // Toute erreur est attrapée en bas et affichée proprement, avec un code de retour.
    try
    {
        const Options options = analyserArguments(argc, argv);
        if (options.aide)
        {
            afficherAide(argv[0]);
            return 0;
        }
        if (options.tests)
        {
            return lancerTousLesTests() == 0 ? 0 : 1;
        }
        if (options.fichier.empty())
        {
            afficherAide(argv[0]);
            return 1;
        }

        // On crée ici les objets et on choisit les classes concrètes :
        // le reste du programme ne manipule que des interfaces.

        std::shared_ptr<const Topologie> topologie;
        if (options.torique)
        {
            topologie = std::make_shared<TopologieToroidale>();
        }
        else
        {
            topologie = std::make_shared<TopologieBornee>();
        }

        Grille grille = LecteurGrille::lire(options.fichier, topologie);
        Jeu jeu(std::move(grille), std::make_unique<RegleConway>());

        std::unique_ptr<IExecuteur> executeur;
        if (options.console)
        {
            // "data/planeur.txt" donne le dossier "planeur_out" (stem enlève dossier et extension)
            const std::string dossier =
                std::filesystem::path(options.fichier).stem().string() + "_out";
            executeur = std::make_unique<ExecuteurConsole>(jeu, dossier, options.nbIterations);
        }
        else
        {
#ifndef SANS_SFML
            executeur = std::make_unique<ExecuteurGraphique>(jeu, options.delaiMs);
#else
            std::cerr << "Cette version a été compilée sans SFML : utilisez --console N.\n";
            return 1;
#endif
        }

        executeur->lancer(); // console ou graphique selon le type réel de l'exécuteur
        return 0;

        // les catch sont essayés dans l'ordre : du plus précis au plus général
    }
    catch (const ExceptionFichierGrille &e)
    {
        std::cerr << "Erreur de fichier : " << e.what() << '\n';
        return 2;
    }
    catch (const std::invalid_argument &e)
    {
        std::cerr << "Erreur : " << e.what() << "\n(--aide pour l'usage)\n";
        return 1;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Erreur inattendue : " << e.what() << '\n';
        return 3;
    }
}
