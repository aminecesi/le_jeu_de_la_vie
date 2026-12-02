#include "AffichageGraphique.h"

#include <algorithm>
#include <string>

#include "../modele/Jeu.h"

AffichageGraphique::AffichageGraphique(int tailleCellule, int delaiMs)
    : tailleCellule_(tailleCellule), delaiMs_(delaiMs) {}

void AffichageGraphique::afficher(const Grille&, int iteration) {
    fenetre_.setTitle("Jeu de la vie - iteration " + std::to_string(iteration));
}

void AffichageGraphique::lancer(Jeu& jeu) {
    const Grille& grille = jeu.getGrille();
    fenetre_.create(sf::VideoMode(static_cast<unsigned>(grille.getNbColonnes() * tailleCellule_),
                                  static_cast<unsigned>(grille.getNbLignes() * tailleCellule_)),
                    "Jeu de la vie");
    fenetre_.setFramerateLimit(60);
    afficher(grille, jeu.getIteration());
    horloge_.restart();
    while (fenetre_.isOpen()) {
        sf::Event evenement;
        while (fenetre_.pollEvent(evenement)) traiterEvenement(evenement);
        if (!enPause_ && !jeu.estTermine() && horloge_.getElapsedTime().asMilliseconds() >= delaiMs_) {
            jeu.iterer();  // le Jeu rappelle afficher() s'il y a une nouvelle génération
            horloge_.restart();
        }
        dessiner(jeu.getGrille());
    }
}

void AffichageGraphique::traiterEvenement(const sf::Event& evenement) {
    if (evenement.type == sf::Event::Closed) {
        fenetre_.close();
    } else if (evenement.type == sf::Event::KeyPressed) {
        if (evenement.key.code == sf::Keyboard::Up) delaiMs_ = std::max(10, delaiMs_ - 20);      // plus rapide
        if (evenement.key.code == sf::Keyboard::Down) delaiMs_ = std::min(2000, delaiMs_ + 20);  // plus lent
        if (evenement.key.code == sf::Keyboard::Space) enPause_ = !enPause_;
    }
}

void AffichageGraphique::dessiner(const Grille& grille) {
    fenetre_.clear(sf::Color::Black);
    sf::RectangleShape carre(sf::Vector2f(tailleCellule_ - 1.f, tailleCellule_ - 1.f));
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            const Cellule& cellule = grille.getCellule(l, c);
            if (!cellule.estVivante() && !cellule.estObstacle()) continue;
            carre.setFillColor(cellule.estObstacle() ? sf::Color(128, 128, 128) : sf::Color::White);
            carre.setPosition(static_cast<float>(c * tailleCellule_), static_cast<float>(l * tailleCellule_));
            fenetre_.draw(carre);
        }
    }
    fenetre_.display();
}
