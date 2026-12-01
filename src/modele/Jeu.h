#pragma once

#include <memory>
#include <vector>

#include "Affichage.h"
#include "Grille.h"
#include "Regle.h"

// Le chef d'orchestre : possède la grille et la règle, compte les
// itérations, prévient les affichages et décide quand s'arrêter.
//
// Condition d'arrêt (énoncé) : la grille n'évolue plus, ou le nombre
// maximal d'itérations est atteint.
class Jeu {
public:
    // iterationMax : nombre maximal d'itérations ; 0 = pas de limite
    // (utile en mode graphique). Lève std::invalid_argument si la règle est
    // nulle ou si iterationMax est négatif.
    Jeu(Grille grille, std::unique_ptr<Regle> regle, int iterationMax);

    // Le Jeu ne possède pas les affichages : ils doivent exister au moins
    // aussi longtemps que lui.
    void ajouterAffichage(Affichage& affichage);

    // Calcule UNE itération si le jeu n'est pas terminé.
    // Renvoie true si une nouvelle génération a été produite.
    // Mode graphique : un appel à chaque "tic" du minuteur.
    bool iterer();

    // Affiche l'état initial, puis itère jusqu'à l'arrêt. Mode console.
    void executer();

    bool estTermine() const { return termine_; }
    int getIteration() const { return iteration_; }
    const Grille& getGrille() const { return grille_; }

private:
    void afficher();  // prévient tous les affichages

    Grille grille_;
    std::unique_ptr<Regle> regle_;
    int iterationMax_;
    int iteration_ = 0;
    bool termine_ = false;
    std::vector<Affichage*> affichages_;
};
