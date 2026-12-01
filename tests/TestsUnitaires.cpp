#include "TestsUnitaires.h"

#include <functional>
#include <iostream>
#include <stdexcept>

#include "../src/modele/Jeu.h"

namespace {

void afficher(const Grille& grille, std::ostream& sortie) {
    for (int l = 0; l < grille.nbLignes(); ++l) {
        sortie << "    ";
        for (int c = 0; c < grille.nbColonnes(); ++c) {
            sortie << grille.cellule(l, c).etat().code() << (c + 1 < grille.nbColonnes() ? " " : "");
        }
        sortie << '\n';
    }
}

// Observateur de test : compte les notifications reçues.
class ObservateurCompteur : public ObservateurJeu {
public:
    void surIteration(const Grille&, int iteration) override {
        ++nbNotifications;
        derniereIteration = iteration;
    }
    void surFin(const Grille&, int, RaisonArret raison) override { raisonFin = raison; }

    int nbNotifications = 0;
    int derniereIteration = -1;
    RaisonArret raisonFin = RaisonArret::EnCours;
};

std::shared_ptr<const Topologie> torique() { return std::make_shared<TopologieTorique>(); }

// ---------------------------------------------------------------- tests

bool testBlocStable() {
    const Grille bloc = grilleDepuisLignes({
        "0000",
        "0110",
        "0110",
        "0000",
    });
    return verifierGrilleApresIterations(bloc, bloc, 10);
}

bool testClignotantPeriode2() {
    const Grille horizontal = grilleDepuisLignes({
        "00000",
        "00000",
        "01110",
        "00000",
        "00000",
    });
    const Grille vertical = grilleDepuisLignes({
        "00000",
        "00100",
        "00100",
        "00100",
        "00000",
    });
    return verifierGrilleApresIterations(horizontal, vertical, 1) &&
           verifierGrilleApresIterations(horizontal, horizontal, 2) &&
           verifierGrilleApresIterations(horizontal, vertical, 51);
}

// Exemple de l'énoncé : un planeur qui se décale d'une case en diagonale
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

// En grille bornée, le planeur s'écrase contre le bord du bas et finit en
// bloc, stable dès l'itération 11 (le jeu doit alors s'arrêter tout seul).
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
    return verifierGrilleApresIterations(initiale, bloc, 100) &&
           jeu.raisonArret() == RaisonArret::Stable && jeu.iteration() == 11;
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

// Bonus torique : en 5x5, le planeur fait le tour de la grille en
// 4 x 5 = 20 itérations et revient exactement à sa position de départ.
bool testPlaneurToriqueRevientAuDepart() {
    const std::vector<std::string> lignes = {
        "01000",
        "00100",
        "11100",
        "00000",
        "00000",
    };
    const Grille initiale = grilleDepuisLignes(lignes, torique());
    return verifierGrilleApresIterations(initiale, initiale, 20);
}

bool testVoisinageTorique() {
    Grille g(4, 4, torique());
    g.definirEtat(0, 0, EtatVivant::instance());
    g.definirEtat(3, 3, EtatVivant::instance());
    g.definirEtat(0, 3, EtatVivant::instance());
    // (0,0) a pour voisines (3,3) et (0,3) via les bords.
    Grille b(4, 4);
    b.definirEtat(0, 0, EtatVivant::instance());
    b.definirEtat(3, 3, EtatVivant::instance());
    b.definirEtat(0, 3, EtatVivant::instance());
    return g.compterVoisinesVivantes(0, 0) == 2 && b.compterVoisinesVivantes(0, 0) == 0;
}

// Bonus obstacles : un obstacle mort entouré de 3 vivantes ne naît pas,
// un obstacle vivant isolé ne meurt pas.
bool testObstaclesNeChangentPas() {
    const Grille initiale = grilleDepuisLignes({
        "11000",
        "12000",
        "00000",
        "00030",
        "00000",
    });
    // Le coin forme un bloc avec l'obstacle mort... qui reste mort : les 3
    // vivantes ont chacune 2 voisines vivantes et survivent.
    return verifierGrilleApresIterations(initiale, initiale, 5);
}

// Un obstacle vivant compte comme une voisine vivante.
bool testObstacleVivantCompteCommeVoisine() {
    // (2,1) a trois voisines vivantes : les deux obstacles vivants et (2,0),
    // donc elle naît. (2,0) a deux voisines vivantes (les obstacles), donc
    // elle survit. Les obstacles, eux, ne bougent pas.
    const Grille initiale = grilleDepuisLignes({
        "000",
        "330",
        "100",
    });
    const Grille attendue = grilleDepuisLignes({
        "000",
        "330",
        "110",
    });
    return verifierGrilleApresIterations(initiale, attendue, 1);
}

bool testArretSurGrilleStable() {
    const Grille bloc = grilleDepuisLignes({"0000", "0110", "0110", "0000"});
    Jeu jeu(bloc, std::make_unique<RegleConway>(), 50);
    ObservateurCompteur obs;
    jeu.ajouterObservateur(obs);
    jeu.executer();
    // Seul l'état initial est notifié, puis arrêt immédiat car stable.
    return jeu.raisonArret() == RaisonArret::Stable && jeu.iteration() == 0 &&
           obs.nbNotifications == 1 && obs.raisonFin == RaisonArret::Stable;
}

bool testArretSurIterationsMax() {
    const Grille clignotant = grilleDepuisLignes({"000", "111", "000"});
    Jeu jeu(clignotant, std::make_unique<RegleConway>(), 7);
    ObservateurCompteur obs;
    jeu.ajouterObservateur(obs);
    jeu.executer();
    // Etat initial + 7 itérations = 8 notifications.
    return jeu.raisonArret() == RaisonArret::IterationsMax && jeu.iteration() == 7 &&
           obs.nbNotifications == 8 && obs.derniereIteration == 7 && !jeu.iterer();
}

bool testReglePersonnalisee() {
    // HighLife : une cellule morte avec 6 voisines naît (impossible avec Conway).
    const Grille initiale = grilleDepuisLignes({"111", "101", "100"});
    Jeu conway(initiale, std::make_unique<RegleConway>(), 1);
    Jeu highLife(initiale, std::make_unique<RegleHighLife>(), 1);
    conway.iterer();
    highLife.iterer();
    return !conway.grille().estVivante(1, 1) && highLife.grille().estVivante(1, 1) &&
           RegleConway().nom() == "Conway (B3/S23)" &&
           RegleNaissanceSurvie({3, 6}, {2, 3}).nom() == "B36/S23";
}

bool testRobustesse() {
    int erreursAttendues = 0;
    try { Grille(0, 5); } catch (const std::invalid_argument&) { ++erreursAttendues; }
    try { Grille(3, 3).cellule(3, 0); } catch (const std::out_of_range&) { ++erreursAttendues; }
    try { EtatCellule::depuisCode(7); } catch (const std::invalid_argument&) { ++erreursAttendues; }
    try { RegleNaissanceSurvie({9}, {}); } catch (const std::invalid_argument&) { ++erreursAttendues; }
    try { Jeu(Grille(2, 2), nullptr, 1); } catch (const std::invalid_argument&) { ++erreursAttendues; }
    try { grilleDepuisLignes({"010", "01"}); } catch (const std::invalid_argument&) { ++erreursAttendues; }
    return erreursAttendues == 6;
}

}  // namespace

Grille grilleDepuisLignes(const std::vector<std::string>& lignes,
                          std::shared_ptr<const Topologie> topologie) {
    std::vector<std::vector<int>> codes;
    for (const std::string& ligne : lignes) {
        std::vector<int> rangee;
        for (char caractere : ligne) {
            if (caractere == ' ') continue;
            if (caractere < '0' || caractere > '9') {
                throw std::invalid_argument(std::string("Caractere invalide : ") + caractere);
            }
            rangee.push_back(caractere - '0');
        }
        if (!codes.empty() && rangee.size() != codes.front().size()) {
            throw std::invalid_argument("Toutes les lignes doivent avoir la meme longueur");
        }
        codes.push_back(rangee);
    }
    if (codes.empty() || codes.front().empty()) {
        throw std::invalid_argument("Grille vide");
    }

    Grille grille(static_cast<int>(codes.size()), static_cast<int>(codes.front().size()),
                  std::move(topologie));
    for (int l = 0; l < grille.nbLignes(); ++l) {
        for (int c = 0; c < grille.nbColonnes(); ++c) {
            grille.definirEtat(l, c, EtatCellule::depuisCode(codes[l][c]));
        }
    }
    return grille;
}

bool verifierGrilleApresIterations(const Grille& initiale, const Grille& attendue,
                                   int nbIterations, std::unique_ptr<Regle> regle) {
    Jeu jeu(initiale, std::move(regle), nbIterations);
    jeu.executer();
    if (jeu.grille() == attendue) return true;

    std::cerr << "  Grille obtenue apres " << jeu.iteration() << " iteration(s) :\n";
    afficher(jeu.grille(), std::cerr);
    std::cerr << "  Grille attendue apres " << nbIterations << " iteration(s) :\n";
    afficher(attendue, std::cerr);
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
        {"Arret au nombre max d'iterations", testArretSurIterationsMax},
        {"Regle personnalisee (HighLife)", testReglePersonnalisee},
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
