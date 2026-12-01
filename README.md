# Jeu de la vie (POO, C++)

Automate cellulaire de John Conway, implémenté en C++17 orienté objet.
Deux modes : console (écriture de chaque itération dans `<fichier>_out/`) et graphique (SFML).

> Ce README couvre la **partie logique** (modèle, règles, jeu, tests, bonus).
> Les sections marquées *(Thibault)* sont à compléter avec la lecture du fichier, le mode console, le mode SFML et le Makefile final.

## Arborescence

```
src/modele/        logique métier, sans aucune dépendance à SFML ni aux fichiers
  EtatCellule.*      hiérarchie des états (vivant, mort, obstacles)
  Regle.*            hiérarchie des règles (Conway, HighLife, générique B/S)
  Cellule.*          une case de la grille
  Topologie.*        grille bornée ou torique (bonus)
  Grille.*           ensemble des cellules + calcul d'une génération
  ObservateurJeu.h   interface de notification (branchement console / GUI)
  Jeu.*              boucle d'itérations et condition d'arrêt
tests/             tests unitaires (grille attendue après n itérations)
docs/              diagramme de classes (PNG, SVG, Mermaid) et guide
```

## Compiler et lancer les tests

Prérequis : un compilateur C++17 (g++ ≥ 9 ou clang++ ≥ 10).

```bash
make tests          # compile puis exécute ./tests_unitaires
```

Sortie attendue : `14/14 tests reussis` (code de retour 0).

## Format du fichier d'entrée

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Première ligne : nombre de lignes puis nombre de colonnes. Ensuite une matrice de codes :

| Code | État | Remarque |
|---|---|---|
| `0` | mort | énoncé |
| `1` | vivant | énoncé |
| `2` | obstacle mort | bonus, ne change jamais |
| `3` | obstacle vivant | bonus, ne change jamais, compte comme voisine vivante |

Un fichier qui n'utilise que `0` et `1` fonctionne exactement comme dans l'énoncé.

## Utilisation *(Thibault)*

```bash
./main <fichier_entree> [options]      # à compléter : mode console / graphique, nb d'itérations, --torique...
```

## Règles du jeu

- Une cellule morte avec exactement 3 voisines vivantes devient vivante.
- Une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.

La simulation s'arrête quand la grille n'évolue plus (`RaisonArret::Stable`) ou après le nombre maximal d'itérations (`RaisonArret::IterationsMax`). Quand la grille est stable, aucune itération supplémentaire n'est produite, donc pas de fichier en double dans `_out`.

## Extensions réalisées

- **Grille torique** : `TopologieTorique`, passée au constructeur de `Grille`.
- **Cellules obstacles** : `EtatObstacleVivant` et `EtatObstacleMort`, codes `2` et `3`. Aucune modification de `Grille`, `Jeu` ni des règles n'a été nécessaire.
- **Changement de règle** : `RegleHighLife` montre qu'on peut changer de règle sans toucher au reste.

## Conception

![Diagramme de classes](docs/diagramme-classes.png)

- Diagramme de classes : [PNG](docs/diagramme-classes.png), [SVG](docs/diagramme-classes.svg) (vectoriel, s'ouvre dans un navigateur), source [Mermaid](docs/diagramme-classes.mmd).
- Choix de conception et branchement de la partie console / SFML : [docs/GUIDE.md](docs/GUIDE.md).
- Diagrammes de séquence et d'activité : *(Thibault)*.
