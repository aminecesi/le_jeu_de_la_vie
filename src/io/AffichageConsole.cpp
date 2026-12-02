#include "AffichageConsole.h"

#include <fstream>
#include <stdexcept>
#include <utility>

#include "../modele/Grille.h"

AffichageConsole::AffichageConsole(std::string dossierSortie) : dossierSortie_(std::move(dossierSortie)) {}

void AffichageConsole::afficher(const Grille& grille, int iteration) {
    const std::string chemin = dossierSortie_ + "/" + std::to_string(iteration) + ".txt";
    std::ofstream sortie(chemin);
    if (!sortie) throw std::runtime_error("Impossible d'ecrire " + chemin);
    sortie << grille.getNbLignes() << ' ' << grille.getNbColonnes() << '\n';
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            const Cellule& cel = grille.getCellule(l, c);
            sortie << (cel.estObstacle() ? 2 : 0) + (cel.estVivante() ? 1 : 0)
                   << (c + 1 < grille.getNbColonnes() ? ' ' : '\n');
        }
    }
}
