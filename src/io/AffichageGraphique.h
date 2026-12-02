#pragma once
#include <SFML/Graphics.hpp>

#include "../modele/Affichage.h"

class Jeu;

// Mode graphique (SFML 2.5, 2.6 ou 3). Seule classe du projet qui dépend de SFML.
// - lancer(jeu) : boucle de la fenêtre (événements, cadence, dessin) ;
// - afficher()  : appelée par le Jeu à chaque nouvelle génération.
class AffichageGraphique : public Affichage {
public:
    AffichageGraphique(int tailleCellule, int delaiMs);
    void afficher(const Grille& grille, int iteration) override;  // met à jour le titre
    void lancer(Jeu& jeu);                                         // rend la main à la fermeture

private:
    void traiterEvenement(const sf::Event& evenement);  // fermeture, flèches, Espace
    void dessiner(const Grille& grille);                // un carré par cellule vivante

    sf::RenderWindow fenetre_;
    sf::Clock horloge_;
    int tailleCellule_;
    int delaiMs_;
    bool enPause_ = false;
};
