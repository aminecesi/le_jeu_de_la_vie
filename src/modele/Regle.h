#pragma once

#include <bitset>
#include <string>
#include <vector>

// Règles de calcul : hiérarchie indépendante de celle des états (exigence de
// l'énoncé : "dont le comportement pourra être redéfini à l'avenir").
//
//   Regle (interface)
//     └── RegleNaissanceSurvie   (règle générique "B.../S...")
//           ├── RegleConway      (B3/S23 : la règle de l'énoncé)
//           └── RegleHighLife    (B36/S23 : exemple de variante)
//
// Ajouter une règle = ajouter une classe, sans toucher au reste (principe
// ouvert/fermé).
class Regle {
public:
    virtual ~Regle() = default;

    // Une cellule morte avec nbVoisinsVivants voisines vivantes devient-elle vivante ?
    virtual bool nait(int nbVoisinsVivants) const = 0;
    // Une cellule vivante avec nbVoisinsVivants voisines vivantes le reste-t-elle ?
    virtual bool survit(int nbVoisinsVivants) const = 0;

    virtual std::string nom() const = 0;
};

// Règle paramétrée par la liste des nombres de voisines qui font naître
// (B pour "birth") et qui font survivre (S pour "survival").
class RegleNaissanceSurvie : public Regle {
public:
    // Lève std::invalid_argument si un nombre n'est pas entre 0 et 8.
    RegleNaissanceSurvie(const std::vector<int>& naissances, const std::vector<int>& survies);

    bool nait(int nbVoisinsVivants) const override;
    bool survit(int nbVoisinsVivants) const override;
    std::string nom() const override;  // par exemple "B3/S23"

private:
    static std::bitset<9> versMasque(const std::vector<int>& nombres);
    static bool contient(const std::bitset<9>& masque, int n);

    std::bitset<9> naissances_;
    std::bitset<9> survies_;
};

// La règle de l'énoncé :
// - une cellule morte avec exactement 3 voisines vivantes devient vivante ;
// - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.
class RegleConway final : public RegleNaissanceSurvie {
public:
    RegleConway() : RegleNaissanceSurvie({3}, {2, 3}) {}
    std::string nom() const override { return "Conway (B3/S23)"; }
};

// Variante connue, fournie pour montrer qu'on peut changer de règle sans
// modifier Grille, Cellule ou Jeu.
class RegleHighLife final : public RegleNaissanceSurvie {
public:
    RegleHighLife() : RegleNaissanceSurvie({3, 6}, {2, 3}) {}
    std::string nom() const override { return "HighLife (B36/S23)"; }
};
