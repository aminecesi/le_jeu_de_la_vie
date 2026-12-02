# Guide : choix de conception

Ce guide explique simplement pourquoi chaque classe existe et comment les deux parties du projet s'assemblent. Le détail complet (diagrammes, justification, tests) est dans le [dossier de conception](Projet_POO_Groupe_5.docx) ; les diagrammes sont dans [`diagrammes/`](diagrammes/README.md).

## 1. Une phrase par classe

| Classe | Responsabilité |
|---|---|
| `EtatCellule`, `EtatVivant`, `EtatMort` | Savoir si l'on est vivant et comment on évolue |
| `Regle`, `RegleConway` | Dire si une cellule naît ou survit selon son nombre de voisines |
| `Cellule` | Porter l'état courant, l'état suivant, et dire si la case est un obstacle |
| `Grille` | Stocker les cellules, compter les voisines (bornée ou torique), calculer une génération |
| `Jeu` | Enchaîner les itérations, prévenir les affichages, décider de l'arrêt |
| `Affichage` | Classe abstraite : ce que la console et SFML doivent fournir |
| `AffichageConsole` | Écrire chaque génération dans `<fichier>_out/<k>.txt` |
| `AffichageGraphique` | Afficher la grille dans une fenêtre SFML et régler la cadence du jeu |
| `LecteurFichier` | Lire et valider le fichier d'entrée, construire la grille |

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

Dimensions nulles ou négatives et jeu sans règle : `std::invalid_argument`. Case hors de la grille : `std::out_of_range`. Fichier d'entrée absent ou mal formé (6 cas : fichier introuvable, en-tête invalide, ligne manquante, mauvais nombre de valeurs, valeur hors de 0..3, contenu en trop) : `std::runtime_error` avec le numéro de ligne. Le `main` fait un seul `try / catch (const std::exception&)`, affiche le message et renvoie 1.

## 3. Tests unitaires

`verifierGrilleApresIterations(initiale, attendue, nbIterations)` (dans `tests/TestsUnitaires.h`) est la fonction demandée par l'énoncé. Les 14 tests couvrent : bloc stable, clignotant, planeur de l'énoncé, planeur qui s'écrase sur le bord (stable à l'itération 11), naissance, isolement, voisinage torique, planeur qui fait le tour d'un tore 5 x 5 en 20 itérations, obstacles, les deux conditions d'arrêt, une autre règle, robustesse.

## 4. Entrées / sorties et assemblage

Les trois classes de `src/io/` se branchent sur le modèle uniquement par ses méthodes publiques (séquences 1 et 3 dans [`diagrammes/`](diagrammes/README.md)).

- **`LecteurFichier::lire(chemin, torique)`** lit le fichier ligne par ligne (`std::getline` puis `std::istringstream`), crée la `Grille`, puis initialise chaque case : `setEtat(EtatVivant::instance())` si le chiffre vaut 1 ou 3, `setObstacle(true)` s'il vaut 2 ou 3.
- **`AffichageConsole`** hérite d'`Affichage` ; `afficher(grille, k)` écrit `k.txt` au format du fichier d'entrée, donc chaque sortie peut être relue comme entrée.
- **`AffichageGraphique`** hérite d'`Affichage` ; `lancer(jeu)` contient la boucle du squelette SFML : traiter les événements (↑ ↓ changent le délai, Espace met en pause), appeler `jeu.iterer()` quand le délai mesuré par une `sf::Clock` est écoulé, puis dessiner. `afficher()` met à jour le titre de la fenêtre.
- **`main.cpp`** analyse les arguments, crée `Jeu(std::move(grille), std::make_unique<RegleConway>(), n)`, inscrit l'affichage du mode choisi, puis appelle `jeu.executer()` (console) ou `graphique.lancer(jeu)` (graphique). Avec `--tests`, il lance les tests unitaires.

### Compilation

Tout compile sans avertissement en C++17 avec `g++ -Wall -Wextra -Wpedantic -Werror`. `make` produit `./jeu_de_la_vie` (avec SFML) ; `make tests` compile et lance les tests seuls, sans SFML. Le mode graphique n'est compilé que si `AVEC_SFML` est défini (le Makefile le fait).

## 5. Si le jury pousse

- **Efficacité** : un seul `std::vector` contigu, aucune allocation pendant les itérations, états partagés.
- **Oscillateurs** : un clignotant ne devient jamais stable ; c'est le nombre maximal d'itérations qui arrête la simulation.
- **Parallélisation (bonus non fait)** : la phase 1 est indépendante cellule par cellule, on pourrait la découper par lignes entre plusieurs threads.
