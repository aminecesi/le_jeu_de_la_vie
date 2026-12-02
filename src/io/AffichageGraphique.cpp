#include "AffichageGraphique.h"

#include <algorithm>
#include <optional>
#include <string>

#include "../modele/Jeu.h"

AffichageGraphique::AffichageGraphique(int tailleCellule, int delaiMs)
    : tailleCellule_(tailleCellule), delaiMs_(delaiMs) {}

void AffichageGraphique::afficher(const Grille&, int iteration) {
    fenetre_.setTitle("Jeu de la vie - iteration " + std::to_string(iteration));
}

void AffichageGraphique::lancer(Jeu& jeu) {
    const Grille& grille = jeu.getGrille();
    const unsigned largeur = static_cast<unsigned>(grille.getNbColonnes() * tailleCellule_);
    const unsigned hauteur = static_cast<unsigned>(grille.getNbLignes() * tailleCellule_);
#if SFML_VERSION_MAJOR >= 3
    fenetre_.create(sf::VideoMode({largeur, hauteur}), "Jeu de la vie");
#else
    fenetre_.create(sf::VideoMode(largeur, hauteur), "Jeu de la vie");
#endif
    fenetre_.setFramerateLimit(60);
    afficher(grille, jeu.getIteration());
    horloge_.restart();
    while (fenetre_.isOpen()) {
#if SFML_VERSION_MAJOR >= 3
        while (const std::optional<sf::Event> evenement = fenetre_.pollEvent()) traiterEvenement(*evenement);
#else
        sf::Event evenement;
        while (fenetre_.pollEvent(evenement)) traiterEvenement(evenement);
#endif
        if (!enPause_ && !jeu.estTermine() && horloge_.getElapsedTime().asMilliseconds() >= delaiMs_) {
            jeu.iterer();  // le Jeu rappelle afficher() s'il y a une nouvelle génération
            horloge_.restart();
        }
        dessiner(jeu.getGrille());
    }
}

void AffichageGraphique::traiterEvenement(const sf::Event& evenement) {
    // L'API des événements a changé entre SFML 2 et SFML 3 : le code accepte les deux.
#if SFML_VERSION_MAJOR >= 3
    if (evenement.is<sf::Event::Closed>()) {
        fenetre_.close();
        return;
    }
    const auto* touche = evenement.getIf<sf::Event::KeyPressed>();
    if (touche == nullptr) return;
    const sf::Keyboard::Key code = touche->code;
#else
    if (evenement.type == sf::Event::Closed) {
        fenetre_.close();
        return;
    }
    if (evenement.type != sf::Event::KeyPressed) return;
    const sf::Keyboard::Key code = evenement.key.code;
#endif
    if (code == sf::Keyboard::Key::Up) delaiMs_ = std::max(10, delaiMs_ - 20);      // plus rapide
    if (code == sf::Keyboard::Key::Down) delaiMs_ = std::min(2000, delaiMs_ + 20);  // plus lent
    if (code == sf::Keyboard::Key::Space) enPause_ = !enPause_;                     // pause
}

void AffichageGraphique::dessiner(const Grille& grille) {
    fenetre_.clear(sf::Color::Black);
    sf::RectangleShape carre(sf::Vector2f(tailleCellule_ - 1.f, tailleCellule_ - 1.f));
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            const Cellule& cellule = grille.getCellule(l, c);
            if (!cellule.estVivante() && !cellule.estObstacle()) continue;
            carre.setFillColor(cellule.estObstacle() ? sf::Color(128, 128, 128) : sf::Color::White);
            carre.setPosition(sf::Vector2f(static_cast<float>(c * tailleCellule_), static_cast<float>(l * tailleCellule_)));
            fenetre_.draw(carre);
        }
    }
    fenetre_.display();
}
