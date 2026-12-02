#include "LecteurFichier.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {
std::runtime_error erreur(int numeroLigne, const std::string& message) {
    return std::runtime_error("Fichier d'entree, ligne " + std::to_string(numeroLigne) + " : " + message);
}
// Retire un éventuel '\r' final (fichier créé sous Windows).
void nettoyer(std::string& ligne) {
    if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
}
bool estVide(const std::string& ligne) {
    return ligne.find_first_not_of(" \t") == std::string::npos;
}
}  // namespace

Grille LecteurFichier::lire(const std::string& chemin, bool torique) const {
    std::ifstream fichier(chemin);
    if (!fichier) throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);

    std::string ligne;
    int numero = 1;
    int nbLignes = 0, nbColonnes = 0;
    std::string reste;
    if (!std::getline(fichier, ligne)) throw erreur(numero, "en-tete manquant");
    nettoyer(ligne);
    std::istringstream entete(ligne);
    if (!(entete >> nbLignes >> nbColonnes) || (entete >> reste) || nbLignes <= 0 || nbColonnes <= 0) {
        throw erreur(numero, "en-tete invalide (attendu : deux entiers > 0)");
    }

    Grille grille(nbLignes, nbColonnes, torique);
    for (int l = 0; l < nbLignes; ++l) {
        ++numero;
        if (!std::getline(fichier, ligne)) throw erreur(numero, "ligne manquante");
        nettoyer(ligne);
        std::istringstream valeurs(ligne);
        for (int c = 0; c < nbColonnes; ++c) {
            int v = 0;
            if (!(valeurs >> v)) throw erreur(numero, "nombre de valeurs different de " + std::to_string(nbColonnes));
            if (v < 0 || v > 3) throw erreur(numero, "valeur " + std::to_string(v) + " invalide (0 a 3 attendu)");
            Cellule& cellule = grille.getCellule(l, c);
            if (v == 1 || v == 3) cellule.setEtat(EtatVivant::instance());
            cellule.setObstacle(v >= 2);
        }
        if (valeurs >> reste) throw erreur(numero, "nombre de valeurs different de " + std::to_string(nbColonnes));
    }
    while (std::getline(fichier, ligne)) {  // seules des lignes vides sont tolérées après la matrice
        ++numero;
        nettoyer(ligne);
        if (!estVide(ligne)) throw erreur(numero, "contenu en trop apres la matrice");
    }
    return grille;
}
