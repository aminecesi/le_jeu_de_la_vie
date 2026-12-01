#pragma once

#include <optional>
#include <string>

struct Position {
    int ligne;
    int colonne;
};

// Façon dont les bords de la grille sont reliés (patron Stratégie).
//
//   Topologie (interface)
//     ├── TopologieBornee   (énoncé de base : pas de voisin hors de la grille)
//     └── TopologieTorique  (bonus : les bords opposés se touchent)
class Topologie {
public:
    virtual ~Topologie() = default;

    // Renvoie la position de la voisine située au décalage (dLigne, dColonne)
    // de "depuis", ou std::nullopt si cette voisine n'existe pas.
    virtual std::optional<Position> voisine(Position depuis, int dLigne, int dColonne,
                                            int nbLignes, int nbColonnes) const = 0;

    virtual std::string nom() const = 0;
};

class TopologieBornee final : public Topologie {
public:
    std::optional<Position> voisine(Position depuis, int dLigne, int dColonne,
                                    int nbLignes, int nbColonnes) const override;
    std::string nom() const override { return "bornee"; }
};

class TopologieTorique final : public Topologie {
public:
    std::optional<Position> voisine(Position depuis, int dLigne, int dColonne,
                                    int nbLignes, int nbColonnes) const override;
    std::string nom() const override { return "torique"; }
};
