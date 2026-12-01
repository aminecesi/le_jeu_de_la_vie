#include "EtatCellule.h"

#include <stdexcept>
#include <string>

#include "Regle.h"

const EtatCellule& EtatCellule::depuisCode(int code) {
    switch (code) {
        case 0: return EtatMort::instance();
        case 1: return EtatVivant::instance();
        case 2: return EtatObstacleMort::instance();
        case 3: return EtatObstacleVivant::instance();
        default:
            throw std::invalid_argument("Code d'etat de cellule inconnu : " + std::to_string(code));
    }
}

// Chaque instance est créée une seule fois, au premier appel (thread-safe en C++11).
const EtatVivant& EtatVivant::instance() {
    static const EtatVivant etat;
    return etat;
}

const EtatMort& EtatMort::instance() {
    static const EtatMort etat;
    return etat;
}

const EtatObstacleVivant& EtatObstacleVivant::instance() {
    static const EtatObstacleVivant etat;
    return etat;
}

const EtatObstacleMort& EtatObstacleMort::instance() {
    static const EtatObstacleMort etat;
    return etat;
}

const EtatCellule& EtatVivant::evoluer(const Regle& regle, int nbVoisinsVivants) const {
    if (regle.survit(nbVoisinsVivants)) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}

const EtatCellule& EtatMort::evoluer(const Regle& regle, int nbVoisinsVivants) const {
    if (regle.nait(nbVoisinsVivants)) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}
