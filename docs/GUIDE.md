# Guide : choix de conception et branchement

Ce guide explique pourquoi chaque classe existe et montre à Thibault comment brancher sa partie.

## 1. Une phrase par classe

| Classe | Responsabilité |
|---|---|
| `EtatCellule`, `EtatVivant`, `EtatMort` | Savoir si l'on est vivant et comment on évolue |
| `Regle`, `RegleConway` | Dire si une cellule naît ou survit selon son nombre de voisines |
| `Cellule` | Porter l'état courant, l'état suivant, et dire si la case est un obstacle |
| `Grille` | Stocker les cellules, compter les voisines (bornée ou torique), calculer une génération |
| `Jeu` | Enchaîner les itérations, prévenir les affichages, décider de l'arrêt |
| `Affichage` | Classe abstraite : ce que la console et SFML doivent fournir |

## 2. Les choix POO

### Hiérarchie des états et polymorphisme (exigé par l'énoncé)

`EtatCellule` est abstraite. `EtatVivant::evoluer` demande `regle.survit(n)`, `EtatMort::evoluer` demande `regle.nait(n)`. La cellule appelle simplement `etat->evoluer(regle, n)` : c'est l'appel virtuel qui choisit le bon comportement, sans aucun `if (vivante)`.

Chaque état existe en un seul exemplaire (`EtatVivant::instance()`), partagé par toutes les cellules : un état ne contient aucune donnée propre à une cellule. Pas de `new`, pas de `delete`, et comparer deux adresses suffit pour savoir si une cellule a changé.

### Hiérarchie des règles indépendante (exigé par l'énoncé)

`Regle` est abstraite (`nait`, `survit`). `RegleConway` l'implémente. Changer de règle = passer un autre objet au `Jeu`, sans toucher à `Grille` ni `Cellule` (patron Stratégie).

### Mise à jour en deux phases

1. `calculerProchainEtat()` : chaque cellule calcule son état t+1 à partir de la grille t ;
2. `appliquerProchainEtat()` : toutes basculent ensemble, et on sait si quelque chose a changé (condition d'arrêt).

### Bonus

- **Torique** : `Grille` a un attribut `torique`. Dans `compterVoisinesVivantes`, les indices sortant de la grille sont ramenés de l'autre côté avec un modulo ; en grille bornée, ils sont ignorés.
- **Obstacles** : `Cellule` a un attribut `obstacle`. Dans `calculerProchainEtat`, un obstacle garde son état. Un obstacle vivant compte comme voisine vivante.

### Découplage affichage / logique (exigé par l'énoncé)

Aucun fichier de `src/modele/` n'inclut SFML ni `<fstream>`. Le `Jeu` ne connaît que la classe abstraite `Affichage` (patron Observateur, inversion des dépendances).

### Robustesse

Dimensions nulles ou négatives et jeu sans règle : `std::invalid_argument`. Case hors de la grille : `std::out_of_range`. Le `main` n'a qu'à faire un `try / catch (const std::exception&)`.

## 3. Tests unitaires

`verifierGrilleApresIterations(initiale, attendue, nbIterations)` (dans `tests/TestsUnitaires.h`) est la fonction demandée par l'énoncé. Les 14 tests couvrent : bloc stable, clignotant, planeur de l'énoncé, planeur qui s'écrase sur le bord (stable à l'itération 11), naissance, isolement, voisinage torique, planeur qui fait le tour d'un tore 5 x 5 en 20 itérations, obstacles, les deux conditions d'arrêt, une autre règle, robustesse.

## 4. Branchement pour Thibault

### LecteurFichier

```cpp
Grille grille(nbLignes, nbColonnes, torique);
Cellule& cellule = grille.getCellule(l, c);
if (chiffre == 1 || chiffre == 3) cellule.setEtat(EtatVivant::instance());
cellule.setObstacle(chiffre == 2 || chiffre == 3);
```

### AffichageConsole

```cpp
class AffichageConsole : public Affichage {
public:
    explicit AffichageConsole(std::string dossier) : dossierSortie_(std::move(dossier)) {}

    void afficher(const Grille& grille, int iteration) override {
        std::ofstream sortie(dossierSortie_ + "/" + std::to_string(iteration) + ".txt");
        sortie << grille.getNbLignes() << ' ' << grille.getNbColonnes() << '\n';
        for (int l = 0; l < grille.getNbLignes(); ++l) {
            for (int c = 0; c < grille.getNbColonnes(); ++c) {
                const Cellule& cel = grille.getCellule(l, c);
                sortie << (cel.estObstacle() ? 2 : 0) + (cel.estVivante() ? 1 : 0)
                       << (c + 1 < grille.getNbColonnes() ? ' ' : '\n');
            }
        }
    }

private:
    std::string dossierSortie_;
};

// Dans le main :
std::filesystem::create_directories(nom + "_out");
Jeu jeu(std::move(grille), std::make_unique<RegleConway>(), nbIterations);
AffichageConsole console(nom + "_out");
jeu.ajouterAffichage(console);
jeu.executer();   // écrit 0.txt (état initial), 1.txt, 2.txt...
```

### AffichageGraphique

```cpp
Jeu jeu(std::move(grille), std::make_unique<RegleConway>(), 0);   // 0 = pas de limite
sf::Clock horloge;
while (fenetre.isOpen()) {
    // ... événements (touches pour changer delaiMs) ...
    if (horloge.getElapsedTime().asMilliseconds() >= delaiMs) {
        jeu.iterer();
        horloge.restart();
    }
    // dessiner chaque case : jeu.getGrille().getCellule(l, c).estVivante() / estObstacle()
}
```

### Compilation

La logique compile sans avertissement en C++17 avec `g++ -Wall -Wextra -Wpedantic -Werror`. Le Makefile final doit compiler tous les `.cpp` de `src/modele/` (et pas `tests/main_tests.cpp` s'il y a déjà un `main`).

## 5. Si le jury pousse

- **Efficacité** : un seul `std::vector` contigu, aucune allocation pendant les itérations, états partagés.
- **Oscillateurs** : un clignotant ne devient jamais stable ; c'est le nombre maximal d'itérations qui arrête la simulation.
- **Parallélisation (bonus non fait)** : la phase 1 est indépendante cellule par cellule, on pourrait la découper par lignes entre plusieurs threads.
