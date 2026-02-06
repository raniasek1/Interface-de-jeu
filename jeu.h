// fichier: jeu.h
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 07-12-2025
// description: Declarations classe Jeu - Livrable 2

#ifndef JEU_H
#define JEU_H

#pragma once
#include "salle.h"
#include <vector>
#include <memory>
#include <string>
#include <map>

namespace Model {

class Jeu {
public:
    Jeu();

    void demarrer();
    void recommencer();
    void deplacer(const std::string& direction);

    bool directionDisponible(const std::string& direction) const;

    std::string getNomSalleActuelle() const;
    std::string getDescriptionSalleActuelle() const;
    std::map<std::string, std::string> getSortiesDisponibles() const;

    Salle* getSalleActuelle() const { return salleActuelle_; }
    const std::vector<std::unique_ptr<Salle>>& getSalles() const { return salles_; }

private:
    std::vector<std::unique_ptr<Salle>> salles_;
    Salle* salleActuelle_;

    void creerSalles();
    void connecterSalles();
    void creerObjets();
    std::string normaliserDirection(const std::string& direction) const;
};

} // namespace Model

#endif // JEU_H
