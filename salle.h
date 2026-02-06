// fichier: salle.h
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 07-12-2025
// description: Declarations de la classe Salle avec objets interactifs

#ifndef SALLE_H
#define SALLE_H

#pragma once
#include <string>
#include <map>
#include <vector>
#include <memory>

namespace Model {

class ObjetInteractif;

class Salle {
public:
    Salle(const std::string& nom, const std::string& description = "");
    ~Salle();

    std::string getNom() const { return nom_; }
    std::string getDescription() const { return description_; }

    void ajouterSortie(const std::string& direction, Salle* salle);
    Salle* getSalleDirection(const std::string& direction) const;
    bool aSortie(const std::string& direction) const;

    const std::map<std::string, Salle*>& getSorties() const { return sorties_; }

    void ajouterObjet(std::unique_ptr<ObjetInteractif> objet);
    const std::vector<std::unique_ptr<ObjetInteractif>>& getObjets() const { return objets_; }
    ObjetInteractif* trouverObjet(const std::string& recherche) const;

    static int getNombreInstances() { return nombreInstances_; }

private:
    std::string nom_;
    std::string description_;
    std::map<std::string, Salle*> sorties_;
    std::vector<std::unique_ptr<ObjetInteractif>> objets_;

    static int nombreInstances_;
};

} // namespace Model

#endif // SALLE_H
