// fichier: objetrevelateur.h
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 19-12-2025
// description: Objet qui revele un autre objet cache (Livrable 2)

#ifndef OBJETREVELATEUR_H
#define OBJETREVELATEUR_H

#pragma once
#include "objetinteractif.h"
#include <memory>

namespace Model {

class ObjetRevelateur : public ObjetInteractif {
public:
    ObjetRevelateur(const std::string& nom,
                    const std::string& description,
                    const std::vector<std::string>& motsCles,
                    const std::string& messageUtilisation,
                    std::unique_ptr<ObjetInteractif> objetRevele);

    std::string utiliser(Salle* salleCourante) override;
    bool estUtilisable() const override { return !utilise_; }

private:
    std::string messageUtilisation_;
    std::unique_ptr<ObjetInteractif> objetRevele_;
    bool utilise_;
};

} // namespace Model

#endif // OBJETREVELATEUR_H
