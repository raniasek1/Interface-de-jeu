// fichier: objetinteractif.h
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 19-12-2025
// description: Classe de base pour les objets interactifs (concu pour Livrable 2)

#ifndef OBJETINTERACTIF_H
#define OBJETINTERACTIF_H

#pragma once
#include <string>
#include <vector>

namespace Model {

class Salle;

class ObjetInteractif {
public:
    ObjetInteractif(const std::string& nom,
                    const std::string& description,
                    const std::vector<std::string>& motsCles);

    virtual ~ObjetInteractif() = default;

    std::string getNom() const { return nom_; }
    std::string getDescription() const { return description_; }

    bool correspondMotCle(const std::string& recherche) const;

    virtual std::string utiliser(Salle* salleCourante) = 0;
    virtual bool estUtilisable() const { return true; }

protected:
    std::string nom_;
    std::string description_;
    std::vector<std::string> motsCles_;
};

} // namespace Model

#endif // OBJETINTERACTIF_H
