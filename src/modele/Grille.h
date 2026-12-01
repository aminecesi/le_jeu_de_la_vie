#pragma once

#include <vector>

#include "Cellule.h"

class Regle;

// Grille rectangulaire de cellules.
// Les cellules sont rangées dans un seul std::vector, ligne après ligne :
// la case (ligne, colonne) est à l'indice ligne * nbColonnes + colonne.
class Grille {
public:
    // Toutes les cellules démarrent mortes.
    // torique = true : les bords opposés se touchent (bonus).
    // Lève std::invalid_argument si une dimension est <= 0.
    Grille(int nbLignes, int nbColonnes, bool torique = false);

    int getNbLignes() const { return nbLignes_; }
    int getNbColonnes() const { return nbColonnes_; }
    bool estTorique() const { return torique_; }

    // Accès à une case. Lève std::out_of_range hors de la grille.
    Cellule& getCellule(int ligne, int colonne);
    const Cellule& getCellule(int ligne, int colonne) const;

    int compterVoisinesVivantes(int ligne, int colonne) const;

    // Passe de la génération t à t+1 avec la règle donnée.
    // Renvoie true si au moins une cellule a changé d'état.
    bool evoluer(const Regle& regle);

private:
    // Position de la case (ligne, colonne) dans le vector.
    // Lève std::out_of_range hors de la grille.
    int indice(int ligne, int colonne) const;

    int nbLignes_;
    int nbColonnes_;
    bool torique_;
    std::vector<Cellule> cellules_;
};
