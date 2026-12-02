#pragma once
#include <string>
#include "../modele/Affichage.h"

// Mode console : écrit chaque génération dans <dossierSortie>/<iteration>.txt,
// au format du fichier d'entrée (0.txt = état initial).
class AffichageConsole : public Affichage {
public:
    explicit AffichageConsole(std::string dossierSortie);
    void afficher(const Grille& grille, int iteration) override;

private:
    std::string dossierSortie_;
};
