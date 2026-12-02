#pragma once
#include <string>
#include "../modele/Grille.h"

// Lit le fichier d'entrée et construit la Grille correspondante.
// Lève std::runtime_error (message avec le numéro de ligne) si le fichier
// est absent ou mal formé.
class LecteurFichier {
public:
    Grille lire(const std::string& chemin, bool torique = false) const;
};
