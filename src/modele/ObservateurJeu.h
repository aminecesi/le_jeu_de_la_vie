#pragma once

class Grille;

enum class RaisonArret {
    EnCours,        // le jeu n'est pas terminé
    Stable,         // la grille n'évolue plus
    IterationsMax,  // le nombre maximal d'itérations est atteint
};

// Point de branchement pour la partie de Thibault (patron Observateur).
// Le mode console implémente cette interface pour écrire un fichier par
// itération ; le mode graphique peut l'utiliser aussi, ou simplement lire
// Jeu::grille() à chaque image.
//
// Le Jeu ne connaît que cette interface : la logique métier ne dépend ni des
// fichiers ni de SFML (principe d'inversion des dépendances).
class ObservateurJeu {
public:
    virtual ~ObservateurJeu() = default;

    // Appelée pour l'état initial (iteration = 0) puis après chaque itération.
    virtual void surIteration(const Grille& grille, int iteration) = 0;

    // Appelée une fois quand le jeu s'arrête. Par défaut, ne fait rien.
    virtual void surFin(const Grille& /*grille*/, int /*iteration*/, RaisonArret /*raison*/) {}
};
