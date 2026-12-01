#include "Jeu.h"

#include <stdexcept>

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle, int iterationsMax)
    : grille_(std::move(grille)), regle_(std::move(regle)), iterationsMax_(iterationsMax) {
    if (!regle_) {
        throw std::invalid_argument("Le jeu a besoin d'une regle");
    }
    if (iterationsMax_ < SANS_LIMITE) {
        throw std::invalid_argument("Nombre d'iterations maximal invalide");
    }
    if (iterationsMax_ == 0) {
        raisonArret_ = RaisonArret::IterationsMax;
    }
}

void Jeu::ajouterObservateur(ObservateurJeu& observateur) {
    observateurs_.push_back(&observateur);
}

bool Jeu::iterer() {
    if (estTermine()) return false;

    if (!grille_.evoluer(*regle_)) {
        terminer(RaisonArret::Stable);
        return false;
    }

    ++iteration_;
    notifierIteration();

    if (iterationsMax_ != SANS_LIMITE && iteration_ >= iterationsMax_) {
        terminer(RaisonArret::IterationsMax);
    }
    return true;
}

void Jeu::executer() {
    if (iteration_ == 0) notifierIteration();  // état initial
    while (iterer()) {
    }
}

void Jeu::definirEtat(int ligne, int colonne, const EtatCellule& etat) {
    grille_.definirEtat(ligne, colonne, etat);
    if (raisonArret_ == RaisonArret::Stable) {
        raisonArret_ = RaisonArret::EnCours;
    }
}

void Jeu::notifierIteration() const {
    for (ObservateurJeu* observateur : observateurs_) {
        observateur->surIteration(grille_, iteration_);
    }
}

void Jeu::terminer(RaisonArret raison) {
    raisonArret_ = raison;
    for (ObservateurJeu* observateur : observateurs_) {
        observateur->surFin(grille_, iteration_, raison);
    }
}
