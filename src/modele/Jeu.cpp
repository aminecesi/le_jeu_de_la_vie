#include "Jeu.h"

#include <stdexcept>
#include <utility>

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle, int iterationMax)
    : grille_(std::move(grille)), regle_(std::move(regle)), iterationMax_(iterationMax) {
    if (!regle_) {
        throw std::invalid_argument("Le jeu a besoin d'une regle");
    }
    if (iterationMax_ < 0) {
        throw std::invalid_argument("Le nombre maximal d'iterations ne peut pas etre negatif");
    }
}

void Jeu::ajouterAffichage(Affichage& affichage) {
    affichages_.push_back(&affichage);
}

bool Jeu::iterer() {
    if (termine_) return false;

    // La grille n'a pas changé : elle est stable, le jeu s'arrête.
    if (!grille_.evoluer(*regle_)) {
        termine_ = true;
        return false;
    }

    ++iteration_;
    afficher();

    // Nombre maximal d'itérations atteint (0 = pas de limite).
    if (iterationMax_ > 0 && iteration_ >= iterationMax_) {
        termine_ = true;
    }
    return true;
}

void Jeu::executer() {
    if (iteration_ == 0) afficher();  // état initial
    while (iterer()) {
    }
}

void Jeu::afficher() {
    for (Affichage* affichage : affichages_) {
        affichage->afficher(grille_, iteration_);
    }
}
