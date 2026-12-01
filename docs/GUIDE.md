# Guide : choix de conception et branchement

Ce guide sert deux usages : préparer l'oral (pourquoi chaque classe existe, quels principes elle illustre) et montrer à Thibault comment brancher sa partie.

## 1. Vue d'ensemble en une phrase par classe

| Classe | Responsabilité unique |
|---|---|
| `EtatCellule` et ses 4 sous-classes | Savoir si l'on est vivant, si l'on est un obstacle, et comment on évolue |
| `Regle` et ses sous-classes | Dire si une cellule naît ou survit selon son nombre de voisines |
| `Cellule` | Porter un état courant et l'état calculé pour l'itération suivante |
| `Topologie` (bornée, torique) | Dire qui est voisin de qui au bord de la grille |
| `Grille` | Stocker les cellules, compter les voisines, calculer une génération |
| `Jeu` | Enchaîner les itérations et décider de l'arrêt |
| `ObservateurJeu` | Prévenir l'extérieur (console, GUI) sans que le jeu les connaisse |

## 2. Les choix POO à savoir expliquer

### Hiérarchie des états et polymorphisme d'héritage (exigé par l'énoncé)

`EtatCellule` est une classe abstraite. Chaque état redéfinit `evoluer(regle, n)` :

- `EtatVivant::evoluer` demande `regle.survit(n)` ;
- `EtatMort::evoluer` demande `regle.nait(n)` ;
- les obstacles renvoient `*this`, donc ne changent jamais.

Résultat : nulle part dans le code on n'écrit `if (cellule vivante) ... else ...`. C'est l'appel virtuel qui choisit le bon comportement. C'est l'argument central à donner à l'oral.

Question probable : *« pourquoi pas un simple booléen ? »* Réponse : avec un booléen, ajouter les obstacles aurait obligé à modifier la logique de calcul partout. Avec la hiérarchie, on a seulement **ajouté deux classes** (principe ouvert/fermé).

### Une seule instance par état (patron Poids-mouche)

Un état ne contient aucune donnée propre à une cellule. Il est donc inutile d'en créer un par cellule : chaque état existe une seule fois (`EtatVivant::instance()`), et une `Cellule` garde juste un pointeur `const EtatCellule*` vers lui. Conséquences :

- une grille de 1000 x 1000 ne crée que 4 objets d'état, pas un million ;
- pas de `new` ni de `delete`, donc pas de fuite mémoire possible ;
- la copie d'une cellule ou d'une grille est triviale.

La copie des états est interdite (`= delete`) pour garantir l'unicité.

### Hiérarchie des règles indépendante (exigé par l'énoncé)

`Regle` est une interface (que des méthodes virtuelles pures). `RegleNaissanceSurvie` stocke les nombres de voisines dans deux `std::bitset<9>` (notation B3/S23). `RegleConway` et `RegleHighLife` en héritent. Changer de règle = passer un autre objet au `Jeu`, sans toucher à `Grille` ni `Cellule`.

C'est le patron **Stratégie** : l'algorithme de décision est un objet interchangeable.

### Mise à jour en deux phases

Toutes les cellules doivent calculer l'état t+1 à partir de la grille t. Si on mettait à jour au fil de l'eau, une cellule verrait des voisines déjà passées en t+1. D'où :

1. `preparerEvolution()` : chaque cellule calcule et mémorise son prochain état ;
2. `appliquerEvolution()` : toutes basculent, et l'on sait au passage si quelque chose a changé (utile pour la condition d'arrêt).

Avantage par rapport à recopier toute la grille à chaque tour : aucune allocation par itération.

### Topologie : grille bornée ou torique (bonus)

Encore une Stratégie. `Grille::compterVoisinesVivantes` demande à la topologie la position de chaque voisine. `TopologieBornee` renvoie `std::nullopt` hors de la grille, `TopologieTorique` replie les indices avec un modulo. La grille ne contient aucun `if (torique)`.

La topologie n'a pas d'état, elle est partagée via `std::shared_ptr<const Topologie>` entre les copies de grille.

### Jeu et condition d'arrêt

`Jeu::iterer()` fait une seule itération ; `Jeu::executer()` boucle jusqu'à l'arrêt. Deux raisons d'arrêt, représentées par `enum class RaisonArret` :

- `Stable` : `Grille::evoluer` a renvoyé `false`, aucune cellule n'a changé ;
- `IterationsMax` : on a atteint le nombre demandé.

Le `Jeu` possède sa grille (par valeur) et sa règle (`std::unique_ptr`) : la propriété est claire et la mémoire libérée automatiquement (RAII).

### Découplage GUI / logique (exigé par l'énoncé)

Aucun fichier de `src/modele/` n'inclut SFML ni `<fstream>`. Le `Jeu` ne connaît que l'interface `ObservateurJeu` (patron **Observateur**). C'est l'**inversion des dépendances** : le module de haut niveau (le jeu) dépend d'une abstraction, et ce sont la console ou la GUI qui l'implémentent.

### Robustesse

Toutes les entrées invalides lèvent une exception standard avec un message clair : dimensions nulles ou négatives (`invalid_argument`), case hors grille (`out_of_range`), code d'état inconnu, règle avec un nombre de voisines hors de 0 à 8, jeu sans règle. Le `main` de Thibault n'a qu'à faire un `try / catch (const std::exception&)` et afficher `e.what()`.

### SOLID en résumé

| Principe | Où le montrer |
|---|---|
| **S** responsabilité unique | Le tableau de la section 1 |
| **O** ouvert/fermé | Obstacles et HighLife ajoutés sans modifier l'existant |
| **L** substitution de Liskov | Un `EtatObstacleVivant` s'utilise partout où un `EtatVivant` est attendu, il compte bien comme voisin vivant |
| **I** ségrégation des interfaces | `Regle` (2 méthodes), `Topologie` (1 méthode), `ObservateurJeu` (2 méthodes) restent minimales |
| **D** inversion des dépendances | `Jeu` dépend de `Regle` et `ObservateurJeu` (abstractions), pas de la console ni de SFML |

## 3. Tests unitaires

L'énoncé demande une fonction de test paramétrée par la grille attendue et un nombre d'itérations : c'est `verifierGrilleApresIterations(initiale, attendue, nbIterations)` dans `tests/TestsUnitaires.h`. Elle utilise le vrai `Jeu`, donc elle teste aussi la condition d'arrêt. En cas d'échec, elle affiche la grille obtenue et la grille attendue.

Les 14 tests couvrent : bloc stable, clignotant (période 2), planeur de l'énoncé après 4 itérations, planeur qui s'écrase sur le bord et se stabilise à l'itération 11, naissance, mort par isolement, voisinage torique, planeur qui fait le tour d'un tore 5 x 5 en 20 itérations, obstacles figés, obstacle vivant compté comme voisin, les deux conditions d'arrêt, une règle alternative et la robustesse.

Le résultat du planeur contre le bord a été vérifié avec une simulation indépendante.

## 4. Branchement pour Thibault

### Lecture du fichier

Créer la grille, puis remplir chaque case à partir du code lu :

```cpp
Grille grille(nbLignes, nbColonnes);                                  // grille bornée
// ou : Grille grille(nbLignes, nbColonnes, std::make_shared<TopologieTorique>());
grille.definirEtat(ligne, colonne, EtatCellule::depuisCode(code));   // code 0, 1, 2 ou 3
```

`depuisCode` lève `std::invalid_argument` sur un code inconnu, la vérification du contenu est donc déjà faite.

### Mode console : un observateur qui écrit un fichier par itération

```cpp
class ObservateurFichier : public ObservateurJeu {
public:
    explicit ObservateurFichier(std::string dossier) : dossier_(std::move(dossier)) {}

    void surIteration(const Grille& grille, int iteration) override {
        std::ofstream sortie(dossier_ + "/" + std::to_string(iteration) + ".txt");
        sortie << grille.nbLignes() << ' ' << grille.nbColonnes() << '\n';
        for (int l = 0; l < grille.nbLignes(); ++l) {
            for (int c = 0; c < grille.nbColonnes(); ++c) {
                sortie << grille.cellule(l, c).etat().code()
                       << (c + 1 < grille.nbColonnes() ? ' ' : '\n');
            }
        }
    }

private:
    std::string dossier_;
};

// Dans le main :
std::filesystem::create_directories(nomFichierSansExtension + "_out");
Jeu jeu(std::move(grille), std::make_unique<RegleConway>(), nbIterations);
ObservateurFichier observateur(nomFichierSansExtension + "_out");
jeu.ajouterObservateur(observateur);
jeu.executer();   // écrit 0.txt (état initial), 1.txt, 2.txt...
```

### Mode graphique : la vue lit la grille et appelle `iterer()` au rythme voulu

```cpp
Jeu jeu(std::move(grille), std::make_unique<RegleConway>(), Jeu::SANS_LIMITE);
sf::Clock horloge;
while (fenetre.isOpen()) {
    // ... gestion des événements (touches + / - pour changer delaiMs) ...
    if (horloge.getElapsedTime().asMilliseconds() >= delaiMs) {
        jeu.iterer();
        horloge.restart();
    }
    vue.dessiner(fenetre, jeu.grille());   // parcourt grille.cellule(l, c).estVivante() / estObstacle()
}
```

La vue ne modifie jamais la grille directement. Pour le bonus « motifs au clavier », passer par `jeu.definirEtat(l, c, EtatVivant::instance())`, qui relance aussi un jeu arrêté pour stabilité.

### Lancer les tests depuis le programme final

`lancerTestsUnitaires()` renvoie le nombre d'échecs. On peut l'appeler depuis le `main` avec une option `--tests`. Dans ce cas, exclure `tests/main_tests.cpp` de la compilation (sinon deux `main`). Attention : le Makefile SFML fourni compile **tous** les `.cpp` trouvés.

### Compilation

La logique compile sans avertissement en C++17 avec `g++ -Wall -Wextra -Wpedantic -Werror` et avec `clang++ -Wmost -Werror` (options du Makefile SFML fourni). Penser à ajouter `-std=c++17` au Makefile final.

## 5. Points à défendre si le jury pousse

- **Efficacité** : grille dans un seul `std::vector` contigu, pas d'allocation pendant les itérations, états partagés. Le coût d'une itération est proportionnel au nombre de cellules (8 voisines lues par cellule).
- **Arrêt sur oscillateur** : un clignotant ne devient jamais stable, c'est le nombre maximal d'itérations qui arrête la simulation. Détecter les cycles serait une amélioration possible (garder un historique des grilles).
- **Parallélisation (bonus non fait)** : la phase 1 est indépendante cellule par cellule, on pourrait la découper par lignes entre plusieurs `std::thread`. La phase 2 reste séquentielle ou se découpe de la même façon.
