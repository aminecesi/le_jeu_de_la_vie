#pragma once

#include <memory>
#include <vector>

#include "Cellule.h"
#include "Topologie.h"

class Regle;

// Grille rectangulaire de cellules.
// Stockage dans un seul std::vector (ligne après ligne) : une seule
// allocation, cellules contiguës en mémoire, accès en O(1).
class Grille {
public:
    // Toutes les cellules démarrent mortes.
    // Lève std::invalid_argument si une dimension est <= 0 ou si la topologie est nulle.
    Grille(int nbLignes, int nbColonnes,
           std::shared_ptr<const Topologie> topologie = std::make_shared<TopologieBornee>());

    int nbLignes() const { return nbLignes_; }
    int nbColonnes() const { return nbColonnes_; }
    const Topologie& topologie() const { return *topologie_; }

    // Accès aux cellules. Lèvent std::out_of_range hors de la grille.
    const Cellule& cellule(int ligne, int colonne) const;
    bool estVivante(int ligne, int colonne) const;
    void definirEtat(int ligne, int colonne, const EtatCellule& etat);

    int compterVoisinesVivantes(int ligne, int colonne) const;

    // Passe de l'itération t à t+1 avec la règle donnée.
    // Renvoie true si au moins une cellule a changé d'état.
    bool evoluer(const Regle& regle);

    int nbCellulesVivantes() const;

    // Deux grilles sont égales si elles ont la même taille et le même état
    // (même code) en chaque case. Utilisé par les tests unitaires.
    bool operator==(const Grille& autre) const;
    bool operator!=(const Grille& autre) const { return !(*this == autre); }

private:
    std::size_t indice(int ligne, int colonne) const;  // vérifie les bornes

    int nbLignes_;
    int nbColonnes_;
    std::vector<Cellule> cellules_;
    // La topologie est sans état : elle peut être partagée entre copies de grille.
    std::shared_ptr<const Topologie> topologie_;
};
