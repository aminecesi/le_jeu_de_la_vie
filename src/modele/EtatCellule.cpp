#include "EtatCellule.h"

#include "Regle.h"

// Chaque instance est créée une seule fois, au premier appel.
const EtatVivant& EtatVivant::instance() {
    static const EtatVivant etat;
    return etat;
}

const EtatMort& EtatMort::instance() {
    static const EtatMort etat;
    return etat;
}

const EtatCellule& EtatVivant::evoluer(const Regle& regle, int nbVoisinesVivantes) const {
    if (regle.survit(nbVoisinesVivantes)) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}

const EtatCellule& EtatMort::evoluer(const Regle& regle, int nbVoisinesVivantes) const {
    if (regle.nait(nbVoisinesVivantes)) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}
