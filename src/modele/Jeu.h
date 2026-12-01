#pragma once

#include <memory>
#include <vector>

#include "Grille.h"
#include "ObservateurJeu.h"
#include "Regle.h"

// Pilote la simulation : possède la grille et la règle, compte les
// itérations et décide quand s'arrêter.
//
// Condition d'arrêt (énoncé) : la grille n'évolue plus, ou le nombre
// maximal d'itérations est atteint.
class Jeu {
public:
    static constexpr int SANS_LIMITE = -1;

    // iterationsMax : nombre maximal d'itérations, ou Jeu::SANS_LIMITE
    // (utile en mode graphique). Lève std::invalid_argument si la règle est
    // nulle ou si iterationsMax < -1.
    Jeu(Grille grille, std::unique_ptr<Regle> regle, int iterationsMax);

    // Les observateurs ne sont pas possédés par le Jeu : ils doivent vivre au
    // moins aussi longtemps que lui.
    void ajouterObservateur(ObservateurJeu& observateur);

    // Effectue UNE itération (t -> t+1) si le jeu n'est pas terminé.
    // Renvoie true si une nouvelle génération a été produite.
    // Si la grille ne change plus, le jeu passe en état Stable, le compteur
    // n'avance pas et aucun observateur n'est notifié (pas de doublon).
    // Usage typique en mode graphique : un appel par "tic" du minuteur.
    bool iterer();

    // Exécute toute la simulation : notifie l'état initial, puis itère
    // jusqu'à l'arrêt. Usage typique en mode console.
    // Attention : boucle infinie si SANS_LIMITE et que la grille oscille.
    void executer();

    bool estTermine() const { return raisonArret_ != RaisonArret::EnCours; }
    RaisonArret raisonArret() const { return raisonArret_; }
    int iteration() const { return iteration_; }
    int iterationsMax() const { return iterationsMax_; }
    const Grille& grille() const { return grille_; }
    const Regle& regle() const { return *regle_; }

    // Bonus "motifs au clavier" : modifier une case pendant l'exécution.
    // Relance le jeu s'il était arrêté parce que stable.
    void definirEtat(int ligne, int colonne, const EtatCellule& etat);

private:
    void notifierIteration() const;
    void terminer(RaisonArret raison);

    Grille grille_;
    std::unique_ptr<Regle> regle_;
    int iterationsMax_;
    int iteration_ = 0;
    RaisonArret raisonArret_ = RaisonArret::EnCours;
    std::vector<ObservateurJeu*> observateurs_;
};
