// fichier: objetsimple.h
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 19-12-2025
// description: Objet simple sans effet special pour le livrable 2

#ifndef OBJETSIMPLE_H
#define OBJETSIMPLE_H

#pragma once
#include "objetinteractif.h"

namespace Model {

class ObjetSimple : public ObjetInteractif {
public:
    ObjetSimple(const std::string& nom,
                const std::string& description,
                const std::vector<std::string>& motsCles,
                const std::string& messageUtilisation);

    std::string utiliser(Salle* salleCourante) override;

private:
    std::string messageUtilisation_;
};

} // namespace Model

#endif // OBJETSIMPLE_H
