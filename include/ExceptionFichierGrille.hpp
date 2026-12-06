#pragma once
#include <stdexcept>
#include <string>

/** Erreur de lecture ou d'écriture d'un fichier de grille. */
class ExceptionFichierGrille : public std::runtime_error {
public:
    explicit ExceptionFichierGrille(const std::string& message)
        : std::runtime_error(message) {}
};
