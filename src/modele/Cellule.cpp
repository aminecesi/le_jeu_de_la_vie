#include "Cellule.h"

Cellule::Cellule(const EtatCellule& etat) : etat_(&etat), prochainEtat_(&etat) {}

void Cellule::definirEtat(const EtatCellule& etat) {
    etat_ = &etat;
    prochainEtat_ = &etat;
}

void Cellule::preparerEvolution(const Regle& regle, int nbVoisinsVivants) {
    prochainEtat_ = &etat_->evoluer(regle, nbVoisinsVivants);
}

bool Cellule::appliquerEvolution() {
    const bool change = (prochainEtat_ != etat_);
    etat_ = prochainEtat_;
    return change;
}
