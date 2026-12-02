#pragma once

class Grille;

// Point de branchement pour les affichages (console et graphique).
//   - AffichageConsole   : écrit la grille dans <entree>_out/<iteration>.txt
//   - AffichageGraphique : dessine la grille dans une fenêtre SFML
//
// Le Jeu ne connaît que cette classe abstraite : la logique du jeu ne
// dépend ni des fichiers ni de SFML.
class Affichage {
public:
    virtual ~Affichage() = default;

    // Appelée pour l'état initial (iteration = 0) puis après chaque itération.
    virtual void afficher(const Grille& grille, int iteration) = 0;
};
