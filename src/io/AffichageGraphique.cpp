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
    // Agrandit les cases pour que la fenêtre fasse environ 800 x 600 pixels.
    // tailleCellule_ reste le minimum (utile pour les très grandes grilles).
    const int tailleAuto = std::min(800 / grille.getNbColonnes(), 600 / grille.getNbLignes());
    tailleCellule_ = std::max(tailleCellule_, std::min(tailleAuto, 30));
    const unsigned largeur = static_cast<unsigned>(grille.getNbColonnes() * tailleCellule_);
    const unsigned hauteur = static_cast<unsigned>(grille.getNbLignes() * tailleCellule_);
#if SFML_VERSION_MAJOR >= 3
    fenetre_.create(sf::VideoMode({largeur, hauteur}), "Jeu de la vie");
#else
    fenetre_.create(sf::VideoMode(largeur, hauteur), "Jeu de la vie");
#endif
    // Place la fenêtre au centre de l'écran.
#if SFML_VERSION_MAJOR >= 3
    const sf::Vector2u ecran = sf::VideoMode::getDesktopMode().size;
#else
    const sf::Vector2u ecran(sf::VideoMode::getDesktopMode().width, sf::VideoMode::getDesktopMode().height);
#endif
    fenetre_.setPosition(sf::Vector2i(std::max(0, (static_cast<int>(ecran.x) - static_cast<int>(largeur)) / 2),
                                      std::max(0, (static_cast<int>(ecran.y) - static_cast<int>(hauteur)) / 2)));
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
    fenetre_.clear(sf::Color(20, 20, 20));  // fond gris très foncé
    const float taille = static_cast<float>(tailleCellule_);
    const float largeur = taille * static_cast<float>(grille.getNbColonnes());
    const float hauteur = taille * static_cast<float>(grille.getNbLignes());

    // Quadrillage : une ligne par bord de case (seulement si les cases sont assez grandes).
    if (tailleCellule_ >= 6) {
        sf::VertexArray lignes(sf::PrimitiveType::Lines);
        sf::Vertex sommet;
        sommet.color = sf::Color(55, 55, 55);
        for (int c = 0; c <= grille.getNbColonnes(); ++c) {
            sommet.position = sf::Vector2f(taille * static_cast<float>(c), 0.f);
            lignes.append(sommet);
            sommet.position = sf::Vector2f(taille * static_cast<float>(c), hauteur);
            lignes.append(sommet);
        }
        for (int l = 0; l <= grille.getNbLignes(); ++l) {
            sommet.position = sf::Vector2f(0.f, taille * static_cast<float>(l));
            lignes.append(sommet);
            sommet.position = sf::Vector2f(largeur, taille * static_cast<float>(l));
            lignes.append(sommet);
        }
        fenetre_.draw(lignes);
    }

    // Une case : un carré un peu plus petit que la case, pour laisser voir le quadrillage.
    const float marge = tailleCellule_ >= 6 ? 1.f : 0.f;
    sf::RectangleShape carre(sf::Vector2f(taille - 2.f * marge, taille - 2.f * marge));
    for (int l = 0; l < grille.getNbLignes(); ++l) {
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            const Cellule& cellule = grille.getCellule(l, c);
            if (!cellule.estVivante() && !cellule.estObstacle()) continue;
            carre.setFillColor(cellule.estObstacle() ? sf::Color(128, 128, 128) : sf::Color::White);  // obstacle gris, vivante blanche
            carre.setPosition(sf::Vector2f(taille * static_cast<float>(c) + marge, taille * static_cast<float>(l) + marge));
            fenetre_.draw(carre);
        }
    }
    fenetre_.display();
}
