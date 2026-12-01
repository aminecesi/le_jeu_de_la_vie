#pragma once

#include "EtatCellule.h"

class Regle;

// Une case de la grille. Elle délègue son comportement à son état
// (polymorphisme) et garde en plus l'état calculé pour l'itération suivante.
//
// La mise à jour se fait en deux temps pour que toutes les cellules
// calculent leur avenir à partir de la MÊME génération :
//   1. calculerProchainEtat()  : calcule l'état suivant sans l'appliquer ;
//   2. appliquerProchainEtat() : bascule sur l'état suivant.
class Cellule {
public:
    // Une cellule démarre morte et n'est pas un obstacle.
    Cellule();

    bool estVivante() const { return etat_->estVivante(); }
    bool estObstacle() const { return obstacle_; }

    // Change l'état tout de suite (lecture du fichier, clic de souris...).
    void setEtat(const EtatCellule& etat);
    // Bonus : une cellule obstacle ne change plus jamais d'état.
    void setObstacle(bool obstacle) { obstacle_ = obstacle; }

    void calculerProchainEtat(const Regle& regle, int nbVoisinesVivantes);
    // Renvoie true si l'état a changé.
    bool appliquerProchainEtat();

private:
    // Pointeurs vers les instances uniques des états : jamais nuls, jamais
    // possédés par la cellule (aucun delete à faire).
    const EtatCellule* etat_;
    const EtatCellule* prochainEtat_;
    bool obstacle_;
};
