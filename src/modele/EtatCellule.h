#pragma once

class Regle;

// Etat d'une cellule : hiérarchie polymorphe.
//
//   EtatCellule (abstraite)
//     ├── EtatVivant
//     │     └── EtatObstacleVivant   (bonus : ne change jamais)
//     └── EtatMort
//           └── EtatObstacleMort     (bonus : ne change jamais)
//
// Les états ne contiennent aucune donnée propre à une cellule : une seule
// instance de chaque état suffit pour toute la grille (patron Poids-mouche /
// Flyweight). Une Cellule pointe simplement vers l'une de ces instances.
class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    EtatCellule(const EtatCellule&) = delete;
    EtatCellule& operator=(const EtatCellule&) = delete;

    virtual bool estVivante() const = 0;
    virtual bool estObstacle() const { return false; }

    // Code utilisé dans les fichiers : 0 mort, 1 vivant,
    // 2 obstacle mort, 3 obstacle vivant.
    virtual int code() const = 0;

    // Coeur du polymorphisme : chaque état sait comment il évolue.
    // Un état vivant interroge la règle de survie, un état mort la règle de
    // naissance, un obstacle se renvoie lui-même. Aucun "if (vivant)" ailleurs.
    virtual const EtatCellule& evoluer(const Regle& regle, int nbVoisinsVivants) const = 0;

    // Fabrique : retrouve l'état correspondant à un code lu dans un fichier.
    // Lève std::invalid_argument si le code est inconnu.
    static const EtatCellule& depuisCode(int code);

protected:
    EtatCellule() = default;
};

class EtatVivant : public EtatCellule {
public:
    static const EtatVivant& instance();

    bool estVivante() const override { return true; }
    int code() const override { return 1; }
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinsVivants) const override;

protected:
    EtatVivant() = default;
};

class EtatMort : public EtatCellule {
public:
    static const EtatMort& instance();

    bool estVivante() const override { return false; }
    int code() const override { return 0; }
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinsVivants) const override;

protected:
    EtatMort() = default;
};

// Bonus : obstacle vivant. Il compte comme vivant pour ses voisines
// (il hérite de EtatVivant) mais ne change jamais d'état.
class EtatObstacleVivant final : public EtatVivant {
public:
    static const EtatObstacleVivant& instance();

    bool estObstacle() const override { return true; }
    int code() const override { return 3; }
    const EtatCellule& evoluer(const Regle&, int) const override { return *this; }

private:
    EtatObstacleVivant() = default;
};

// Bonus : obstacle mort. Il compte comme mort et ne change jamais d'état.
class EtatObstacleMort final : public EtatMort {
public:
    static const EtatObstacleMort& instance();

    bool estObstacle() const override { return true; }
    int code() const override { return 2; }
    const EtatCellule& evoluer(const Regle&, int) const override { return *this; }

private:
    EtatObstacleMort() = default;
};
