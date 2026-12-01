#pragma once

#include <memory>
#include <string>
#include <vector>

#include "../src/modele/Grille.h"
#include "../src/modele/Regle.h"

// Construit une grille à partir de lignes de codes, au même format que le
// fichier d'entrée (0 mort, 1 vivant, 2 obstacle mort, 3 obstacle vivant).
// Les espaces sont ignorés : "0 1 0" et "010" sont équivalents.
Grille grilleDepuisLignes(const std::vector<std::string>& lignes,
                          std::shared_ptr<const Topologie> topologie =
                              std::make_shared<TopologieBornee>());

// Fonction de test exigée par l'énoncé : paramétrée par la grille attendue et
// un nombre d'itérations. Lance un Jeu sur "initiale" pendant nbIterations
// itérations (ou jusqu'à stabilité) et compare le résultat à "attendue".
// En cas d'échec, affiche la grille obtenue et la grille attendue.
bool verifierGrilleApresIterations(const Grille& initiale, const Grille& attendue,
                                   int nbIterations,
                                   std::unique_ptr<Regle> regle = std::make_unique<RegleConway>());

// Lance tous les tests et affiche le bilan. Renvoie le nombre d'échecs
// (0 = tout est bon), ce qui permet de l'utiliser comme code de retour.
int lancerTestsUnitaires();
