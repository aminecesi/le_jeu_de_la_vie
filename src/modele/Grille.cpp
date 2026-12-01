#include "Grille.h"

#include <stdexcept>
#include <string>

#include "Regle.h"

Grille::Grille(int nbLignes, int nbColonnes, bool torique)
    : nbLignes_(nbLignes), nbColonnes_(nbColonnes), torique_(torique) {
    if (nbLignes <= 0 || nbColonnes <= 0) {
        throw std::invalid_argument("Dimensions de grille invalides : " + std::to_string(nbLignes) +
                                    " x " + std::to_string(nbColonnes));
    }
    cellules_.resize(static_cast<std::size_t>(nbLignes * nbColonnes));
}

int Grille::indice(int ligne, int colonne) const {
    if (ligne < 0 || ligne >= nbLignes_ || colonne < 0 || colonne >= nbColonnes_) {
        throw std::out_of_range("Case hors de la grille : (" + std::to_string(ligne) + ", " +
                                std::to_string(colonne) + ")");
    }
    return ligne * nbColonnes_ + colonne;
}

Cellule& Grille::getCellule(int ligne, int colonne) {
    return cellules_[static_cast<std::size_t>(indice(ligne, colonne))];
}

const Cellule& Grille::getCellule(int ligne, int colonne) const {
    return cellules_[static_cast<std::size_t>(indice(ligne, colonne))];
}

int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int total = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dl == 0 && dc == 0) continue;  // la cellule elle-même

            int l = ligne + dl;
            int c = colonne + dc;
            if (torique_) {
                // Les bords se rejoignent : -1 devient la dernière ligne, etc.
                l = (l + nbLignes_) % nbLignes_;
                c = (c + nbColonnes_) % nbColonnes_;
            } else if (l < 0 || l >= nbLignes_ || c < 0 || c >= nbColonnes_) {
                continue;  // grille bornée : pas de voisine hors de la grille
            }

            if (getCellule(l, c).estVivante()) ++total;
        }
    }
    return total;
}

bool Grille::evoluer(const Regle& regle) {
    // Phase 1 : chaque cellule calcule son état t+1 à partir de la grille t.
    for (int l = 0; l < nbLignes_; ++l) {
        for (int c = 0; c < nbColonnes_; ++c) {
            getCellule(l, c).calculerProchainEtat(regle, compterVoisinesVivantes(l, c));
        }
    }
    // Phase 2 : toutes les cellules basculent en même temps.
    bool aChange = false;
    for (Cellule& cellule : cellules_) {
        if (cellule.appliquerProchainEtat()) aChange = true;
    }
    return aChange;
}
