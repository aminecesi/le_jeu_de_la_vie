#pragma once

class Regle;

// Etat d'une cellule : hiérarchie de classes + polymorphisme d'héritage.
//
//   EtatCellule (abstraite)
//     ├── EtatVivant
//     └── EtatMort
//
// Un état ne contient aucune donnée propre à une cellule : il existe une
// seule instance de chaque état (instance()), partagée par toutes les
// cellules. Une Cellule pointe simplement vers l'une de ces deux instances.
class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    // Un état existe en un seul exemplaire : on interdit la copie.
    EtatCellule(const EtatCellule&) = delete;
    EtatCellule& operator=(const EtatCellule&) = delete;

    virtual bool estVivante() const = 0;

    // Coeur du polymorphisme : chaque état sait comment il évolue.
    // Un état vivant interroge la règle de survie, un état mort la règle de
    // naissance. Aucun "if (vivante)" n'est nécessaire ailleurs.
    virtual const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const = 0;

protected:
    EtatCellule() = default;  // seules les classes filles peuvent construire un état
};

class EtatVivant final : public EtatCellule {
public:
    static const EtatVivant& instance();

    bool estVivante() const override { return true; }
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const override;

private:
    EtatVivant() = default;
};

class EtatMort final : public EtatCellule {
public:
    static const EtatMort& instance();

    bool estVivante() const override { return false; }
    const EtatCellule& evoluer(const Regle& regle, int nbVoisinesVivantes) const override;

private:
    EtatMort() = default;
};
