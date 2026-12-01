# Diagramme de classes

![Diagramme de classes](diagramme-classes.png)

Version vectorielle : `diagramme-classes.svg`. Source Mermaid : `diagramme-classes.mmd` (GitHub l'affiche ci-dessous ; sinon, coller le contenu dans https://mermaid.live).

En bleu, la logique du jeu (Amine). En vert, les entrées / sorties (Thibault).

## Les relations

| De | Lien | Vers | Signification |
|---|---|---|---|
| Jeu | Composition 1 — 1 | Grille | Le jeu possède sa grille |
| Jeu | Composition 1 — 1 | Regle | Le jeu possède la règle qu'il applique |
| Jeu | Agrégation 1 — 0..* | Affichage | Le jeu prévient des affichages qu'il ne possède pas |
| Grille | Composition 1 — 1..* | Cellule | La grille contient toutes ses cellules |
| Cellule | Association — 1 | EtatCellule | Chaque cellule pointe vers son état courant |
| EtatVivant, EtatMort | Héritage | EtatCellule | Les deux sortes d'état |
| EtatCellule | Dépendance | Regle | L'état demande à la règle s'il naît ou survit |
| RegleConway | Héritage | Regle | La règle de l'énoncé (B3/S23) |
| AffichageConsole, AffichageGraphique | Héritage | Affichage | Mode console (fichiers `_out`) et mode SFML |
| LecteurFichier | Dépendance | Grille | Crée la grille à partir du fichier d'entrée |

```mermaid
classDiagram
    direction TB
    class Jeu {
        -grille : Grille
        -regle : Regle
        -affichages : vector~Affichage*~
        -iterationMax : int
        -iteration : int
        -termine : bool
        +Jeu(grille, regle, iterationMax)
        +ajouterAffichage(a : Affichage)
        +iterer() bool
        +executer()
        +estTermine() bool
        +getIteration() int
        +getGrille() Grille
    }
    class Grille {
        -nbLignes : int
        -nbColonnes : int
        -torique : bool
        -cellules : vector~Cellule~
        +Grille(nbLignes, nbColonnes, torique)
        +getNbLignes() int
        +getNbColonnes() int
        +getCellule(l, c) Cellule
        +compterVoisinesVivantes(l, c) int
        +evoluer(regle : Regle) bool
        -indice(l, c) int
    }
    class Cellule {
        -etat : EtatCellule
        -prochainEtat : EtatCellule
        -obstacle : bool
        +Cellule()
        +estVivante() bool
        +estObstacle() bool
        +setEtat(e : EtatCellule)
        +setObstacle(b : bool)
        +calculerProchainEtat(regle, n : int)
        +appliquerProchainEtat() bool
    }
    class EtatCellule {
        <<abstract>>
        +estVivante()* bool
        +evoluer(regle, n : int)* EtatCellule
    }
    class EtatVivant {
        +instance()$ EtatVivant
        +estVivante() bool
        +evoluer(regle, n) EtatCellule
    }
    class EtatMort {
        +instance()$ EtatMort
        +estVivante() bool
        +evoluer(regle, n) EtatCellule
    }
    class Regle {
        <<abstract>>
        +nait(n : int)* bool
        +survit(n : int)* bool
    }
    class RegleConway {
        +nait(n) bool
        +survit(n) bool
    }
    class Affichage {
        <<abstract>>
        +afficher(grille : Grille, iteration : int)*
    }
    class AffichageConsole {
        -dossierSortie : string
        +afficher(grille, iteration)
    }
    class AffichageGraphique {
        -fenetre : sf::RenderWindow
        -delaiMs : int
        +afficher(grille, iteration)
    }
    class LecteurFichier {
        +lire(chemin : string) Grille
    }
    Jeu "1" *-- "1" Grille : possède
    Jeu "1" *-- "1" Regle : applique
    Jeu "1" o-- "0..*" Affichage : notifie
    Grille "1" *-- "1..*" Cellule : contient
    Cellule --> "1" EtatCellule : état courant
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    Regle <|-- RegleConway
    EtatCellule ..> Regle : utilise
    Affichage <|-- AffichageConsole
    Affichage <|-- AffichageGraphique
    LecteurFichier ..> Grille : crée
```
