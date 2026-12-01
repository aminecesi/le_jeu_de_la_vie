#include "TestsUnitaires.h"

#include <functional>
#include <iostream>
#include <stdexcept>

#include "../src/modele/Jeu.h"

namespace {

// Chiffre d'une case, comme dans les fichiers : 0, 1, 2 ou 3.
int code(const Cellule& cellule) {
    return (cellule.estObstacle() ? 2 : 0) + (cellule.estVivante() ? 1 : 0);
}

void afficherGrille(const Grille& grille, std::ostream& sortie) {
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        sortie << "    ";
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            sortie << code(grille.getCellule(l, c)) << ' ';
        }
        sortie << '\n';
    }
}

// Affichage de test : compte combien de fois le Jeu l'a prévenu.
class AffichageCompteur : public Affichage {
public:
    void afficher(const Grille&, int iteration) override {
        ++nbAppels;
        derniereIteration = iteration;
    }
    int nbAppels = 0;
    int derniereIteration = -1;
};

// Une autre règle, définie seulement ici, pour prouver qu'on peut changer
// de règle sans toucher au moteur : HighLife (naissance avec 3 ou 6).
class RegleHighLife : public Regle {
public:
    bool nait(int n) const override { return n == 3 || n == 6; }
    bool survit(int n) const override { return n == 2 || n == 3; }
};

// ---------------------------------------------------------------- tests

bool testBlocStable() {
    const Grille bloc = grilleDepuisLignes({"0000", "0110", "0110", "0000"});
    return verifierGrilleApresIterations(bloc, bloc, 10);
}

bool testClignotantPeriode2() {
    const Grille horizontal = grilleDepuisLignes({"00000", "00000", "01110", "00000", "00000"});
    const Grille vertical = grilleDepuisLignes({"00000", "00100", "00100", "00100", "00000"});
    return verifierGrilleApresIterations(horizontal, vertical, 1) &&
           verifierGrilleApresIterations(horizontal, horizontal, 2) &&
           verifierGrilleApresIterations(horizontal, vertical, 51);
}

// Exemple de l'énoncé : le planeur se décale d'une case en diagonale
// toutes les 4 itérations.
bool testPlaneurEnonce() {
    const Grille initiale = grilleDepuisLignes({
        "0 0 1 0 0 0 0 0 0 0",
        "0 0 0 1 0 0 0 0 0 0",
        "0 1 1 1 0 0 0 0 0 0",
        "0 0 0 0 0 0 0 0 0 0",
        "0 0 0 0 0 0 0 0 0 0",
    });
    const Grille apres4 = grilleDepuisLignes({
        "0 0 0 0 0 0 0 0 0 0",
        "0 0 0 1 0 0 0 0 0 0",
        "0 0 0 0 1 0 0 0 0 0",
        "0 0 1 1 1 0 0 0 0 0",
        "0 0 0 0 0 0 0 0 0 0",
    });
    return verifierGrilleApresIterations(initiale, apres4, 4);
}

// En grille bornée, le planeur s'écrase contre le bord du bas et devient un
// bloc, stable dès l'itération 11 : le jeu doit s'arrêter tout seul.
bool testPlaneurBordFinitEnBloc() {
    const Grille initiale = grilleDepuisLignes({
        "0 0 1 0 0 0 0 0 0 0",
        "0 0 0 1 0 0 0 0 0 0",
        "0 1 1 1 0 0 0 0 0 0",
        "0 0 0 0 0 0 0 0 0 0",
        "0 0 0 0 0 0 0 0 0 0",
    });
    const Grille bloc = grilleDepuisLignes({
        "0 0 0 0 0 0 0 0 0 0",
        "0 0 0 0 0 0 0 0 0 0",
        "0 0 0 0 0 0 0 0 0 0",
        "0 0 0 0 1 1 0 0 0 0",
        "0 0 0 0 1 1 0 0 0 0",
    });
    Jeu jeu(initiale, std::make_unique<RegleConway>(), 100);
    jeu.executer();
    return verifierGrilleApresIterations(initiale, bloc, 100) && jeu.estTermine() &&
           jeu.getIteration() == 11;
}

bool testCelluleIsoleeMeurt() {
    const Grille initiale = grilleDepuisLignes({"000", "010", "000"});
    const Grille vide = grilleDepuisLignes({"000", "000", "000"});
    return verifierGrilleApresIterations(initiale, vide, 1);
}

bool testNaissanceAvecTroisVoisines() {
    const Grille initiale = grilleDepuisLignes({"110", "100", "000"});
    const Grille attendue = grilleDepuisLignes({"110", "110", "000"});
    return verifierGrilleApresIterations(initiale, attendue, 1);
}

// Bonus torique : la case (0,0) a pour voisines (3,3) et (0,3) via les bords.
bool testVoisinageTorique() {
    const Grille torique = grilleDepuisLignes({"1001", "0000", "0000", "0001"}, true);
    const Grille bornee = grilleDepuisLignes({"1001", "0000", "0000", "0001"}, false);
    return torique.compterVoisinesVivantes(0, 0) == 2 && bornee.compterVoisinesVivantes(0, 0) == 0;
}

// Bonus torique : en 5x5, le planeur fait le tour de la grille en
// 4 x 5 = 20 itérations et revient exactement à sa position de départ.
bool testPlaneurToriqueRevientAuDepart() {
    const Grille initiale = grilleDepuisLignes({"01000", "00100", "11100", "00000", "00000"}, true);
    return verifierGrilleApresIterations(initiale, initiale, 20);
}

// Bonus obstacles : l'obstacle mort (2) entouré de 3 vivantes ne naît pas,
// l'obstacle vivant isolé (3) ne meurt pas.
bool testObstaclesNeChangentPas() {
    const Grille initiale = grilleDepuisLignes({"11000", "12000", "00000", "00030", "00000"});
    return verifierGrilleApresIterations(initiale, initiale, 5);
}

// Un obstacle vivant compte comme une voisine vivante.
bool testObstacleVivantCompteCommeVoisine() {
    const Grille initiale = grilleDepuisLignes({"000", "330", "100"});
    const Grille attendue = grilleDepuisLignes({"000", "330", "110"});
    return verifierGrilleApresIterations(initiale, attendue, 1);
}

bool testArretSurGrilleStable() {
    const Grille bloc = grilleDepuisLignes({"0000", "0110", "0110", "0000"});
    Jeu jeu(bloc, std::make_unique<RegleConway>(), 50);
    AffichageCompteur affichage;
    jeu.ajouterAffichage(affichage);
    jeu.executer();
    // Seul l'état initial est affiché, puis arrêt immédiat car stable.
    return jeu.estTermine() && jeu.getIteration() == 0 && affichage.nbAppels == 1;
}

bool testArretSurIterationMax() {
    const Grille clignotant = grilleDepuisLignes({"000", "111", "000"});
    Jeu jeu(clignotant, std::make_unique<RegleConway>(), 7);
    AffichageCompteur affichage;
    jeu.ajouterAffichage(affichage);
    jeu.executer();
    // Etat initial + 7 itérations = 8 affichages.
    return jeu.estTermine() && jeu.getIteration() == 7 && affichage.nbAppels == 8 &&
           affichage.derniereIteration == 7 && !jeu.iterer();
}

// Changer de règle sans modifier le moteur : avec HighLife, une cellule
// morte entourée de 6 vivantes naît ; avec Conway, non.
bool testAutreRegle() {
    const Grille initiale = grilleDepuisLignes({"111", "101", "100"});
    Jeu conway(initiale, std::make_unique<RegleConway>(), 1);
    Jeu highLife(initiale, std::make_unique<RegleHighLife>(), 1);
    conway.iterer();
    highLife.iterer();
    return !conway.getGrille().getCellule(1, 1).estVivante() &&
           highLife.getGrille().getCellule(1, 1).estVivante();
}

bool testRobustesse() {
    int erreursDetectees = 0;
    try { Grille(0, 5); } catch (const std::invalid_argument&) { ++erreursDetectees; }
    try { Grille(3, 3).getCellule(3, 0); } catch (const std::out_of_range&) { ++erreursDetectees; }
    try { Jeu(Grille(2, 2), nullptr, 1); } catch (const std::invalid_argument&) { ++erreursDetectees; }
    try { Jeu(Grille(2, 2), std::make_unique<RegleConway>(), -1); } catch (const std::invalid_argument&) { ++erreursDetectees; }
    try { grilleDepuisLignes({"010", "01"}); } catch (const std::invalid_argument&) { ++erreursDetectees; }
    try { grilleDepuisLignes({"070"}); } catch (const std::invalid_argument&) { ++erreursDetectees; }
    return erreursDetectees == 6;
}

}  // namespace

Grille grilleDepuisLignes(const std::vector<std::string>& lignes, bool torique) {
    std::vector<std::string> chiffres;
    for (const std::string& ligne : lignes) {
        std::string rangee;
        for (char caractere : ligne) {
            if (caractere == ' ') continue;
            if (caractere < '0' || caractere > '3') {
                throw std::invalid_argument(std::string("Caractere invalide : ") + caractere);
            }
            rangee += caractere;
        }
        if (!chiffres.empty() && rangee.size() != chiffres.front().size()) {
            throw std::invalid_argument("Toutes les lignes doivent avoir la meme longueur");
        }
        chiffres.push_back(rangee);
    }
    if (chiffres.empty() || chiffres.front().empty()) {
        throw std::invalid_argument("Grille vide");
    }

    Grille grille(static_cast<int>(chiffres.size()), static_cast<int>(chiffres.front().size()), torique);
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            const int code = chiffres[l][c] - '0';  // '2' - '0' = 2
            Cellule& cellule = grille.getCellule(l, c);
            if (code == 1 || code == 3) cellule.setEtat(EtatVivant::instance());
            cellule.setObstacle(code >= 2);
        }
    }
    return grille;
}

bool grillesIdentiques(const Grille& a, const Grille& b) {
    if (a.getNbLignes() != b.getNbLignes() || a.getNbColonnes() != b.getNbColonnes()) return false;
    for (int l = 0; l < a.getNbLignes(); ++l) {
        for (int c = 0; c < a.getNbColonnes(); ++c) {
            if (code(a.getCellule(l, c)) != code(b.getCellule(l, c))) return false;
        }
    }
    return true;
}

bool verifierGrilleApresIterations(const Grille& initiale, const Grille& attendue,
                                   int nbIterations, std::unique_ptr<Regle> regle) {
    Jeu jeu(initiale, std::move(regle), nbIterations);
    jeu.executer();
    if (grillesIdentiques(jeu.getGrille(), attendue)) return true;

    std::cerr << "  Grille obtenue apres " << jeu.getIteration() << " iteration(s) :\n";
    afficherGrille(jeu.getGrille(), std::cerr);
    std::cerr << "  Grille attendue apres " << nbIterations << " iteration(s) :\n";
    afficherGrille(attendue, std::cerr);
    return false;
}

int lancerTestsUnitaires() {
    const std::vector<std::pair<std::string, std::function<bool()>>> tests = {
        {"Bloc stable", testBlocStable},
        {"Clignotant de periode 2", testClignotantPeriode2},
        {"Planeur de l'enonce (4 iterations)", testPlaneurEnonce},
        {"Planeur contre le bord finit en bloc", testPlaneurBordFinitEnBloc},
        {"Cellule isolee meurt", testCelluleIsoleeMeurt},
        {"Naissance avec 3 voisines", testNaissanceAvecTroisVoisines},
        {"Bonus torique : voisinage", testVoisinageTorique},
        {"Bonus torique : planeur fait le tour", testPlaneurToriqueRevientAuDepart},
        {"Bonus obstacles : ne changent pas", testObstaclesNeChangentPas},
        {"Bonus obstacles : obstacle vivant compte", testObstacleVivantCompteCommeVoisine},
        {"Arret quand la grille est stable", testArretSurGrilleStable},
        {"Arret au nombre max d'iterations", testArretSurIterationMax},
        {"Changer de regle sans toucher au moteur", testAutreRegle},
        {"Robustesse (erreurs detectees)", testRobustesse},
    };

    int echecs = 0;
    for (const auto& [nom, test] : tests) {
        bool reussi = false;
        try {
            reussi = test();
        } catch (const std::exception& e) {
            std::cerr << "  Exception inattendue : " << e.what() << '\n';
        }
        std::cout << (reussi ? "[ OK ]   " : "[ECHEC]  ") << nom << '\n';
        if (!reussi) ++echecs;
    }
    std::cout << '\n' << (tests.size() - echecs) << "/" << tests.size() << " tests reussis\n";
    return echecs;
}
