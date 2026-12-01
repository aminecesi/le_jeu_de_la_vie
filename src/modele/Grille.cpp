#include "Grille.h"

#include <stdexcept>
#include <string>

#include "Regle.h"

Grille::Grille(int nbLignes, int nbColonnes, std::shared_ptr<const Topologie> topologie)
    : nbLignes_(nbLignes), nbColonnes_(nbColonnes), topologie_(std::move(topologie)) {
    if (nbLignes <= 0 || nbColonnes <= 0) {
        throw std::invalid_argument("Dimensions de grille invalides : " + std::to_string(nbLignes) +
                                    " x " + std::to_string(nbColonnes));
    }
    if (!topologie_) {
        throw std::invalid_argument("La topologie de la grille ne peut pas etre nulle");
    }
    cellules_.assign(static_cast<std::size_t>(nbLignes) * static_cast<std::size_t>(nbColonnes),
                     Cellule());
}

std::size_t Grille::indice(int ligne, int colonne) const {
    if (ligne < 0 || ligne >= nbLignes_ || colonne < 0 || colonne >= nbColonnes_) {
        throw std::out_of_range("Position hors de la grille : (" + std::to_string(ligne) + ", " +
                                std::to_string(colonne) + ")");
    }
    return static_cast<std::size_t>(ligne) * static_cast<std::size_t>(nbColonnes_) +
           static_cast<std::size_t>(colonne);
}

const Cellule& Grille::cellule(int ligne, int colonne) const {
    return cellules_[indice(ligne, colonne)];
}

bool Grille::estVivante(int ligne, int colonne) const {
    return cellule(ligne, colonne).estVivante();
}

void Grille::definirEtat(int ligne, int colonne, const EtatCellule& etat) {
    cellules_[indice(ligne, colonne)].definirEtat(etat);
}

int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int total = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dl == 0 && dc == 0) continue;  // la cellule elle-même
            const std::optional<Position> p =
                topologie_->voisine({ligne, colonne}, dl, dc, nbLignes_, nbColonnes_);
            if (p && estVivante(p->ligne, p->colonne)) {
                ++total;
            }
        }
    }
    return total;
}

bool Grille::evoluer(const Regle& regle) {
    // Phase 1 : chaque cellule calcule son état t+1 à partir de la grille t.
    for (int l = 0; l < nbLignes_; ++l) {
        for (int c = 0; c < nbColonnes_; ++c) {
            cellules_[indice(l, c)].preparerEvolution(regle, compterVoisinesVivantes(l, c));
        }
    }
    // Phase 2 : toutes les cellules basculent ensemble.
    bool aChange = false;
    for (Cellule& cellule : cellules_) {
        if (cellule.appliquerEvolution()) aChange = true;
    }
    return aChange;
}

int Grille::nbCellulesVivantes() const {
    int total = 0;
    for (const Cellule& cellule : cellules_) {
        if (cellule.estVivante()) ++total;
    }
    return total;
}

bool Grille::operator==(const Grille& autre) const {
    if (nbLignes_ != autre.nbLignes_ || nbColonnes_ != autre.nbColonnes_) return false;
    for (std::size_t i = 0; i < cellules_.size(); ++i) {
        if (cellules_[i].etat().code() != autre.cellules_[i].etat().code()) return false;
    }
    return true;
}
