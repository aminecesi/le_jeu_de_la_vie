#pragma once

#include <memory>
#include <string>
#include <vector>

#include "../src/modele/Grille.h"
#include "../src/modele/Regle.h"

// Construit une grille à partir de lignes de chiffres, au même format que le
// fichier d'entrée : 0 mort, 1 vivant, 2 obstacle mort, 3 obstacle vivant.
// Les espaces sont ignorés : "0 1 0" et "010" sont équivalents.
// Lève std::invalid_argument si les lignes sont incohérentes.
Grille grilleDepuisLignes(const std::vector<std::string>& lignes, bool torique = false);

// Vrai si les deux grilles ont la même taille et le même état en chaque case.
bool grillesIdentiques(const Grille& a, const Grille& b);

// Fonction de test exigée par l'énoncé : paramétrée par la grille attendue et
// un nombre d'itérations. Lance un Jeu sur "initiale" pendant nbIterations
// itérations (ou jusqu'à stabilité) et compare le résultat à "attendue".
// En cas d'échec, affiche la grille obtenue et la grille attendue.
bool verifierGrilleApresIterations(const Grille& initiale, const Grille& attendue,
                                   int nbIterations,
                                   std::unique_ptr<Regle> regle = std::make_unique<RegleConway>());

// Lance tous les tests et affiche le bilan. Renvoie le nombre d'échecs.
int lancerTestsUnitaires();
