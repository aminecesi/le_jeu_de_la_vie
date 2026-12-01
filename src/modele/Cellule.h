#pragma once

#include "EtatCellule.h"

class Regle;

// Une cellule de la grille. Elle délègue tout son comportement à son état
// (composition + polymorphisme) et garde en plus l'état calculé pour
// l'itération suivante.
//
// La mise à jour se fait en deux temps pour que toutes les cellules
// calculent leur futur à partir de la MÊME génération t :
//   1. preparerEvolution()  : calcule l'état t+1 sans l'appliquer ;
//   2. appliquerEvolution() : bascule sur l'état t+1.
class Cellule {
public:
    explicit Cellule(const EtatCellule& etat = EtatMort::instance());

    const EtatCellule& etat() const { return *etat_; }
    bool estVivante() const { return etat_->estVivante(); }
    bool estObstacle() const { return etat_->estObstacle(); }

    // Change l'état immédiatement (chargement du fichier, motif posé au clavier...).
    void definirEtat(const EtatCellule& etat);

    void preparerEvolution(const Regle& regle, int nbVoisinsVivants);
    // Renvoie true si l'état a changé.
    bool appliquerEvolution();

private:
    // Pointeurs vers les instances uniques des états (jamais nuls, jamais
    // possédés : pas de delete à faire).
    const EtatCellule* etat_;
    const EtatCellule* prochainEtat_;
};
