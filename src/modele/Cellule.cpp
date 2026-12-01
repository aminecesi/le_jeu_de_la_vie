#include "Cellule.h"

Cellule::Cellule()
    : etat_(&EtatMort::instance()), prochainEtat_(&EtatMort::instance()), obstacle_(false) {}

void Cellule::setEtat(const EtatCellule& etat) {
    etat_ = &etat;
    prochainEtat_ = &etat;
}

void Cellule::calculerProchainEtat(const Regle& regle, int nbVoisinesVivantes) {
    if (obstacle_) {
        prochainEtat_ = etat_;  // un obstacle garde toujours son état
    } else {
        prochainEtat_ = &etat_->evoluer(regle, nbVoisinesVivantes);  // appel polymorphe
    }
}

bool Cellule::appliquerProchainEtat() {
    const bool change = (prochainEtat_ != etat_);
    etat_ = prochainEtat_;
    return change;
}
