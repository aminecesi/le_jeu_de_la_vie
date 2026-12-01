#include "Topologie.h"

std::optional<Position> TopologieBornee::voisine(Position depuis, int dLigne, int dColonne,
                                                 int nbLignes, int nbColonnes) const {
    const int l = depuis.ligne + dLigne;
    const int c = depuis.colonne + dColonne;
    if (l < 0 || l >= nbLignes || c < 0 || c >= nbColonnes) {
        return std::nullopt;
    }
    return Position{l, c};
}

std::optional<Position> TopologieTorique::voisine(Position depuis, int dLigne, int dColonne,
                                                  int nbLignes, int nbColonnes) const {
    // "+ nbLignes" évite un modulo négatif quand on sort par le haut ou la gauche.
    const int l = ((depuis.ligne + dLigne) % nbLignes + nbLignes) % nbLignes;
    const int c = ((depuis.colonne + dColonne) % nbColonnes + nbColonnes) % nbColonnes;
    return Position{l, c};
}
