# Jeu de la vie (POO, C++)

Automate cellulaire de John Conway, implémenté en C++17 orienté objet.
Deux modes : console (écriture de chaque itération dans `<fichier>_out/`) et graphique (SFML).

> Ce README couvre la **partie logique** (états, cellules, règles, grille, jeu, tests, bonus).
> Les sections marquées *(Thibault)* sont à compléter avec la lecture du fichier, le mode console, le mode SFML et le Makefile final.

## Arborescence

```
src/modele/        logique du jeu, sans aucune dépendance à SFML ni aux fichiers
  EtatCellule.*      hiérarchie des états : EtatCellule, EtatVivant, EtatMort
  Regle.h            hiérarchie des règles : Regle, RegleConway
  Cellule.*          une case de la grille (état, prochain état, obstacle)
  Grille.*           ensemble des cellules + calcul d'une génération (bornée ou torique)
  Affichage.h        classe abstraite de branchement pour la console et SFML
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

Première ligne : nombre de lignes puis nombre de colonnes. Ensuite une matrice de chiffres :

| Chiffre | Case | Remarque |
|---|---|---|
| `0` | morte | énoncé |
| `1` | vivante | énoncé |
| `2` | obstacle mort | bonus, ne change jamais |
| `3` | obstacle vivant | bonus, ne change jamais, compte comme voisine vivante |

Un fichier qui n'utilise que `0` et `1` fonctionne exactement comme dans l'énoncé.

## Utilisation *(Thibault)*

```bash
./main <fichier_entree> [options]      # à compléter : mode console / graphique, nb d'itérations, torique...
```

## Règles du jeu

- Une cellule morte avec exactement 3 voisines vivantes devient vivante.
- Une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.

La simulation s'arrête quand la grille n'évolue plus, ou après le nombre maximal d'itérations (`0` = pas de limite, pour le mode graphique). Quand la grille est stable, aucune itération supplémentaire n'est produite, donc pas de fichier en double dans `_out`.

## Extensions réalisées

- **Grille torique** : `Grille(nbLignes, nbColonnes, true)`, les bords opposés se touchent.
- **Cellules obstacles** : `Cellule::setObstacle(true)`, chiffres `2` et `3` dans le fichier. Une cellule obstacle garde toujours son état.
- **Changement de règle** : il suffit d'écrire une classe fille de `Regle` ; les tests en montrent une (HighLife) sans modifier le moteur.

## Conception

![Diagramme de classes](docs/diagramme-classes.png)

- Diagramme de classes : [PNG](docs/diagramme-classes.png), [SVG](docs/diagramme-classes.svg), source [Mermaid](docs/diagramme-classes.mmd), et le [tableau des relations](docs/diagramme-classes.md).
- Choix de conception et branchement de la partie console / SFML : [docs/GUIDE.md](docs/GUIDE.md).
- Diagrammes de séquence et d'activité : *(Thibault)*.
