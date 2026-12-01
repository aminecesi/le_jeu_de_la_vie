#pragma once

// Règles du jeu : hiérarchie indépendante de celle des états (l'énoncé
// demande que leur comportement puisse être redéfini).
//
//   Regle (abstraite)
//     └── RegleConway
//
// Pour changer de règle, il suffit d'écrire une nouvelle classe fille de
// Regle : ni Cellule, ni Grille, ni Jeu ne changent.
class Regle {
public:
    virtual ~Regle() = default;

    // Une cellule morte avec n voisines vivantes devient-elle vivante ?
    virtual bool nait(int nbVoisinesVivantes) const = 0;
    // Une cellule vivante avec n voisines vivantes le reste-t-elle ?
    virtual bool survit(int nbVoisinesVivantes) const = 0;
};

// La règle de l'énoncé :
// - une cellule morte avec exactement 3 voisines vivantes devient vivante ;
// - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.
class RegleConway final : public Regle {
public:
    bool nait(int nbVoisinesVivantes) const override { return nbVoisinesVivantes == 3; }
    bool survit(int nbVoisinesVivantes) const override {
        return nbVoisinesVivantes == 2 || nbVoisinesVivantes == 3;
    }
};
