// fichier: objetcle.h
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 19-12-2025
// description: Objet cle qui deverrouille une nouvelle salle pour le LIVRABLE 2.

#ifndef OBJETCLE_H
#define OBJETCLE_H

#pragma once
#include "objetinteractif.h"

namespace Model {

class ObjetCle : public ObjetInteractif {
public:
    ObjetCle(const std::string& nom,
             const std::string& description,
             const std::vector<std::string>& motsCles,
             const std::string& messageUtilisation,
             Salle* salleCible,
             const std::string& direction);

    std::string utiliser(Salle* salleCourante) override;
    bool estUtilisable() const override { return !utilise_; }

private:
    std::string messageUtilisation_;
    Salle* salleCible_;
    std::string direction_;
    bool utilise_;
};

} // namespace Model

#endif // OBJETCLE_H
