# Jeu de la vie – Projet POO (C++17, SFML)

Automate cellulaire de John Conway, implémenté en C++17 orienté objet par le groupe 5
(Amine Khenissi, Thibault Fernandez, Emirkan Yilmaz), CESI CP A2, 2026-2027.

Deux modes : **console** (chaque itération est écrite dans `<fichier>_out/`) et **graphique** (fenêtre SFML à vitesse réglable).

## Documentation

| Document | Contenu |
|---|---|
| [`docs/Livrable 1 BLOC 2.docx`](docs/Livrable%201%20BLOC%202.docx) | Dossier de conception et de réalisation : diagrammes UML, choix POO, environnement, tests |
| [`docs/Annexe_Code_source_Groupe_5.docx`](docs/Annexe_Code_source_Groupe_5.docx) | Annexe : code source complet, Makefile et README |
| [`docs/diagrammes/`](docs/diagrammes/README.md) | Diagrammes de classes, de séquence et d'activité (PNG, SVG, sources Mermaid) |
| [`docs/GUIDE.md`](docs/GUIDE.md) | Choix de conception expliqués simplement, préparation de l'oral |

![Diagramme de classes](docs/diagrammes/C1_classes.png)

## Arborescence

```
src/modele/   logique du jeu, sans aucune dépendance à SFML ni aux fichiers
  EtatCellule.*   hiérarchie des états : EtatCellule, EtatVivant, EtatMort
  Regle.h         hiérarchie des règles : Regle, RegleConway
  Cellule.*       une case de la grille (état, prochain état, obstacle)
  Grille.*        ensemble des cellules + calcul d'une génération (bornée ou torique)
  Affichage.h     classe abstraite de branchement pour la console et SFML
  Jeu.*           boucle d'itérations et condition d'arrêt
src/io/       entrées / sorties
  LecteurFichier.*      lecture et validation du fichier d'entrée
  AffichageConsole.*    écriture de <fichier>_out/<k>.txt
  AffichageGraphique.*  fenêtre SFML (seule classe qui dépend de SFML)
src/main.cpp  point d'entrée : arguments, création des objets, gestion des erreurs
tests/        tests unitaires (grille attendue après n itérations)
docs/         dossier de conception, annexe code, diagrammes UML, guide
exemples/     fichiers d'entrée d'exemple (planeur.txt, canon.txt)
```

## Compiler

Prérequis : g++ ≥ 9 (C++17), make, SFML 2.5, 2.6 ou 3 (`sudo apt-get install libsfml-dev`).

```
make            # programme complet : ./jeu_de_la_vie
make tests      # tests unitaires seuls (sans SFML) : 14/14 tests reussis
```

## Utilisation

```
./jeu_de_la_vie <fichier> console <n> [--torique]    # n >= 1 itérations au maximum
./jeu_de_la_vie <fichier> graphique [n] [--torique]  # n = 0 ou absent : pas de limite
./jeu_de_la_vie --tests                              # lance les 14 tests unitaires
```

Mode console : le dossier `<nom du fichier sans extension>_out/` reçoit `0.txt` (état initial),
puis `1.txt`, `2.txt`… au format du fichier d'entrée. La simulation s'arrête quand la grille
n'évolue plus ou après `n` itérations. Exemple : `./jeu_de_la_vie exemples/planeur.txt console 20`
écrit `0.txt` à `11.txt`, car le planeur devient un bloc stable contre le bord à l'itération 11.

Mode graphique : la simulation démarre à l'ouverture de la fenêtre. ↑ accélère, ↓ ralentit,
Espace met en pause. Les cellules vivantes sont blanches, les obstacles gris.

Code de retour : 0 si tout s'est bien passé, 1 en cas d'erreur (message sur la sortie d'erreur)
ou de test échoué.

## Format du fichier d'entrée

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Première ligne : nombre de lignes puis nombre de colonnes. Ensuite, une ligne de la matrice
par ligne de la grille : 0 morte, 1 vivante (énoncé), 2 obstacle mort, 3 obstacle vivant (bonus).
Un fichier qui n'utilise que 0 et 1 fonctionne exactement comme dans l'énoncé.

## Règles du jeu

- Une cellule morte avec exactement 3 voisines vivantes devient vivante.
- Une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.

## Extensions réalisées

- Grille torique : option `--torique` (les bords opposés se touchent).
- Cellules obstacles : chiffres 2 et 3 ; une cellule obstacle garde toujours son état.
- Changement de règle : il suffit d'écrire une classe fille de `Regle` (les tests en montrent une, HighLife).
