# Diagramme de classes

![Diagramme de classes](diagramme-classes.png)

Version vectorielle : `diagramme-classes.svg`. Version Mermaid ci-dessous (même contenu).

Source Mermaid : `diagramme-classes.mmd`. GitHub l'affiche directement ci-dessous. Sinon, coller le contenu dans https://mermaid.live pour exporter en PNG ou SVG.

```mermaid
classDiagram
    direction TB

    class EtatCellule {
        <<abstract>>
        +estVivante() bool*
        +estObstacle() bool
        +code() int*
        +evoluer(regle: Regle, nbVoisinesVivantes: int) EtatCellule*
        +depuisCode(code: int) EtatCellule$
    }
    class EtatVivant {
        +instance() EtatVivant$
        +estVivante() bool
        +code() int
        +evoluer(regle, n) EtatCellule
    }
    class EtatMort {
        +instance() EtatMort$
        +estVivante() bool
        +code() int
        +evoluer(regle, n) EtatCellule
    }
    class EtatObstacleVivant {
        +instance() EtatObstacleVivant$
        +estObstacle() bool
        +code() int
        +evoluer(regle, n) EtatCellule
    }
    class EtatObstacleMort {
        +instance() EtatObstacleMort$
        +estObstacle() bool
        +code() int
        +evoluer(regle, n) EtatCellule
    }
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    EtatVivant <|-- EtatObstacleVivant
    EtatMort <|-- EtatObstacleMort

    class Regle {
        <<interface>>
        +nait(nbVoisinesVivantes: int) bool*
        +survit(nbVoisinesVivantes: int) bool*
        +nom() string*
    }
    class RegleNaissanceSurvie {
        -naissances_: bitset~9~
        -survies_: bitset~9~
        +RegleNaissanceSurvie(naissances: vector~int~, survies: vector~int~)
        +nait(n: int) bool
        +survit(n: int) bool
        +nom() string
    }
    class RegleConway {
        +RegleConway()
        +nom() string
    }
    class RegleHighLife {
        +RegleHighLife()
        +nom() string
    }
    Regle <|.. RegleNaissanceSurvie
    RegleNaissanceSurvie <|-- RegleConway
    RegleNaissanceSurvie <|-- RegleHighLife

    class Cellule {
        -etat_: EtatCellule pointeur
        -prochainEtat_: EtatCellule pointeur
        +Cellule(etat: EtatCellule)
        +etat() EtatCellule
        +estVivante() bool
        +estObstacle() bool
        +definirEtat(etat: EtatCellule)
        +preparerEvolution(regle: Regle, nbVoisinesVivantes: int)
        +appliquerEvolution() bool
    }
    Cellule --> "1" EtatCellule : etat courant
    Cellule ..> Regle : utilise

    class Topologie {
        <<interface>>
        +voisine(depuis: Position, dLigne: int, dColonne: int, nbLignes: int, nbColonnes: int) optional~Position~*
        +nom() string*
    }
    class TopologieBornee
    class TopologieTorique
    Topologie <|.. TopologieBornee
    Topologie <|.. TopologieTorique

    class Grille {
        -nbLignes_: int
        -nbColonnes_: int
        -cellules_: vector~Cellule~
        -topologie_: shared_ptr~const Topologie~
        +Grille(nbLignes: int, nbColonnes: int, topologie: Topologie)
        +nbLignes() int
        +nbColonnes() int
        +cellule(ligne: int, colonne: int) Cellule
        +estVivante(ligne: int, colonne: int) bool
        +definirEtat(ligne: int, colonne: int, etat: EtatCellule)
        +compterVoisinesVivantes(ligne: int, colonne: int) int
        +evoluer(regle: Regle) bool
        +nbCellulesVivantes() int
        +operator==(autre: Grille) bool
    }
    Grille *-- "1..*" Cellule : contient
    Grille o-- "1" Topologie : voisinage

    class RaisonArret {
        <<enumeration>>
        EnCours
        Stable
        IterationsMax
    }

    class ObservateurJeu {
        <<interface>>
        +surIteration(grille: Grille, iteration: int)*
        +surFin(grille: Grille, iteration: int, raison: RaisonArret)
    }

    class Jeu {
        +int SANS_LIMITE$
        -grille_: Grille
        -regle_: unique_ptr~Regle~
        -iterationsMax_: int
        -iteration_: int
        -raisonArret_: RaisonArret
        -observateurs_: vector~ObservateurJeu pointeur~
        +Jeu(grille: Grille, regle: unique_ptr~Regle~, iterationsMax: int)
        +ajouterObservateur(obs: ObservateurJeu)
        +iterer() bool
        +executer()
        +estTermine() bool
        +raisonArret() RaisonArret
        +iteration() int
        +grille() Grille
        +definirEtat(ligne: int, colonne: int, etat: EtatCellule)
    }
    Jeu *-- "1" Grille
    Jeu *-- "1" Regle
    Jeu o-- "0..*" ObservateurJeu : notifie
    Jeu --> RaisonArret

    %% Partie Thibault (indicatif) : elle se branche sur ObservateurJeu et Jeu
    class ObservateurFichier {
        <<Thibault>>
        +surIteration(grille, iteration)
    }
    class VueSFML {
        <<Thibault>>
    }
    ObservateurJeu <|.. ObservateurFichier
    VueSFML ..> Jeu : lit grille() / appelle iterer()
```
