#include "ExecuteurConsole.hpp"
#include <filesystem>
#include <iostream>
#include "EcrivainGrille.hpp"
#include "ExceptionFichierGrille.hpp"

// jeu_ est une référence : elle doit être initialisée ici, dans la liste d'initialisation
ExecuteurConsole::ExecuteurConsole(Jeu& jeu, std::string dossierSortie, int nbIterations)
    : jeu_(jeu), dossierSortie_(std::move(dossierSortie)), nbIterations_(nbIterations) {}

void ExecuteurConsole::lancer() {
    // crée le dossier de sortie ; error_code récupère l'erreur sans lancer d'exception
    std::error_code erreur;
    std::filesystem::create_directories(dossierSortie_, erreur);
    if (erreur) {
        throw ExceptionFichierGrille("impossible de créer le dossier " + dossierSortie_ + " : " +
                                     erreur.message());
    }

    for (int i = 1; i <= nbIterations_; ++i) {
        // avancer renvoie false quand la grille ne change plus : on s'arrête
        if (!jeu_.avancer()) {
            std::cout << "La grille est stable depuis l'itération " << (i - 1)
                      << " : arrêt de la simulation.\n";
            return;
        }
        const std::string chemin = dossierSortie_ + "/iteration_" + std::to_string(i) + ".txt";
        EcrivainGrille::ecrire(jeu_.grille(), chemin);
    }
    std::cout << nbIterations_ << " itérations écrites dans " << dossierSortie_ << "/\n";
}
