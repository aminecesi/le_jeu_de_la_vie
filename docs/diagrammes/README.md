# Diagrammes UML

Ces diagrammes sont ceux du dossier de conception ([`../Livrable 1 BLOC 2.docx`](../Livrable%201%20BLOC%202.docx)).
Ils utilisent exactement les noms des classes et des méthodes du code.

| Fichier | Diagramme |
|---|---|
| `C1_classes` | Diagramme de classes |
| `S1_demarrage` | Séquence 1 : démarrage (lecture du fichier, création des objets, lancement du mode) |
| `S2_iteration` | Séquence 2 : une itération (`Jeu::iterer()` puis `Grille::evoluer()`) |
| `S3_modes` | Séquence 3 : modes d'exécution (console et graphique) |
| `A1_activite` | Diagramme d'activité : déroulement du programme et calcul d'une génération |

Chaque diagramme existe en image (`.png`, et `.svg` pour une version vectorielle) et en source Mermaid (`.mmd`).

## Diagramme de classes

![Diagramme de classes](C1_classes.png)

En bleu, la logique du jeu (`src/modele/`). En vert, les entrées / sorties (`src/io/`).

| De | Lien | Vers | Signification |
|---|---|---|---|
| Jeu | Composition 1 — 1 | Grille | Le jeu possède sa grille (par valeur) |
| Jeu | Composition 1 — 1 | Regle | Le jeu possède la règle qu'il applique (`std::unique_ptr`) |
| Jeu | Agrégation 1 — 0..* | Affichage | Le jeu prévient des affichages qu'il ne possède pas |
| Grille | Composition 1 — 1..* | Cellule | La grille contient toutes ses cellules |
| Cellule | Association — 1 | EtatCellule | Chaque cellule pointe vers l'instance partagée de son état |
| EtatVivant, EtatMort | Héritage | EtatCellule | Les deux sortes d'état |
| EtatCellule | Dépendance | Regle | L'état demande à la règle s'il naît ou survit |
| RegleConway | Héritage | Regle | La règle de l'énoncé (naissance à 3, survie à 2 ou 3) |
| AffichageConsole, AffichageGraphique | Héritage | Affichage | Mode console (fichiers `_out`) et mode SFML |
| AffichageGraphique | Dépendance | Jeu | La fenêtre appelle `iterer()` au rythme de son horloge |
| LecteurFichier | Dépendance | Grille | Crée la grille à partir du fichier d'entrée |

## Séquence 1 : démarrage

![Séquence 1](S1_demarrage.png)

`main()` fait lire le fichier par `LecteurFichier`, qui crée la `Grille`. Il crée ensuite le `Jeu` (grille et `RegleConway`)
et l'affichage du mode choisi, puis lance `executer()` (console) ou `lancer(jeu)` (graphique). Toute exception est attrapée
dans `main()`, qui l'affiche et renvoie 1.

## Séquence 2 : une itération

![Séquence 2](S2_iteration.png)

En phase 1, chaque cellule calcule son prochain état par deux appels virtuels : `EtatCellule::evoluer()`, puis
`Regle::survit()` ou `Regle::nait()`. En phase 2, tous les états basculent. Si rien n'a changé, le jeu se termine ; sinon il
prévient les affichages.

## Séquence 3 : modes d'exécution

![Séquence 3](S3_modes.png)

Console : `executer()` écrit `0.txt`, puis un fichier par génération. Graphique : boucle SFML (événements, `iterer()` quand
le délai mesuré par une `sf::Clock` est écoulé, dessin).

## Diagramme d'activité

![Diagramme d'activité](A1_activite.png)

L'action « Calculer la génération suivante ⋔ », utilisée par les deux modes, est détaillée dans le cadre bleu.
L'image assemble deux sources : `A1a_programme.mmd` (programme) et `A1b_generation.mmd` (cadre bleu).

## Régénérer une image

Avec [mermaid-cli](https://github.com/mermaid-js/mermaid-cli) (ou en collant la source dans https://mermaid.live) :

```bash
mmdc -i S2_iteration.mmd -o S2_iteration.png -c config.json -s 3 -b white
mmdc -i A1b_generation.mmd -o A1b_generation.png -c config_wide.json -s 3 -b white
```

`config.json` redonne exactement le style du dossier. Si un nom change dans le code, il faut le reporter dans le diagramme
concerné et dans le dossier de conception.
