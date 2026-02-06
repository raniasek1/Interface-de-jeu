// fichier: jeu.cpp
// auteurs: Taieb Zouari & Rania Sekkaki
// date: 07-12-2025
// description: Logique jeu Livrable 2 - Maison du Maire Marie avec toutes les fonctionalites necessaires du projet
// entier (LIvrable 1 + 2). Cette classe decrit le corps du jeu et les elements que l'utilisateur va voir la description.

#include "jeu.h"
#include "exceptions.h"
#include "objetinteractif.h"
#include "objetsimple.h"
#include "objetcle.h"
#include "objetrevelateur.h"
#include <algorithm>

namespace Model {

Jeu::Jeu() : salleActuelle_(nullptr) {}

void Jeu::demarrer() {
    creerSalles();
    connecterSalles();
    creerObjets();

    if (salles_.empty()) {
        throw AucuneSalleException();
    }

    salleActuelle_ = salles_[0].get();
}

void Jeu::recommencer() {
    if (!salles_.empty()) {
        salleActuelle_ = salles_[0].get();
    }
}

void Jeu::creerSalles() {
    salles_.push_back(std::make_unique<Salle>(
        "Hall d'Entree",
        "Un hall majestueux avec un grand escalier en marbre. "
        "Un lustre en cristal illumine l'espace. Des portraits du Maire Marie ornent les murs. "
        "L'air sent le parfum de roses fraiches."
        ));

    salles_.push_back(std::make_unique<Salle>(
        "Bureau du Maire",
        "Le bureau prive du Maire Marie. Un imposant bureau en acajou trone au centre. "
        "Les etageres debordent de dossiers officiels et de livres de droit. "
        "Une grande fenetre offre une vue sur la ville. Ca sent le cuir et le cafe."
        ));

    salles_.push_back(std::make_unique<Salle>(
        "Bibliotheque",
        "Une bibliotheque magnifique aux murs couverts de livres anciens. "
        "Des fauteuils en velours invitent a la lecture. Une echelle coulissante permet d'atteindre les rayons superieurs. "
        "L'odeur du vieux papier et du bois cire emplit l'air."
        ));

    salles_.push_back(std::make_unique<Salle>(
        "Salle de Reception",
        "Une salle elegante pour recevoir les dignitaires. "
        "Des canapes luxueux entourent une table basse en verre. Un bar bien garni occupe un coin. "
        "Des oeuvres d'art moderne decorent les murs. Tout respire le raffinement."
        ));

    salles_.push_back(std::make_unique<Salle>(
        "Grand Salon",
        "Le coeur de la maison! Un immense salon avec une cheminee en pierre. "
        "Des canapes moelleux font face a une television geante. Un piano a queue trone dans un coin. "
        "De grandes baies vitrees inondent la piece de lumiere naturelle."
        ));

    salles_.push_back(std::make_unique<Salle>(
        "Salle a Manger",
        "Une salle a manger royale avec une table pouvant accueillir 12 convives. "
        "Un service en porcelaine fine est expose dans une vitrine. "
        "Un chandelier imposant pend du plafond. L'atmosphere est solennelle mais chaleureuse."
        ));

    salles_.push_back(std::make_unique<Salle>(
        "Cuisine Gourmet",
        "Une cuisine de chef etoile! Tous les equipements professionnels sont presents. "
        "Un ilot central en marbre domine l'espace. Des herbes fraiches poussent sur le rebord de la fenetre. "
        "Ca sent bon les epices et le pain fraichement cuit."
        ));

    salles_.push_back(std::make_unique<Salle>(
        "Jardin d'Hiver",
        "Une veranda magnifique remplie de plantes exotiques. "
        "Des fougeres geantes, des orchidees rares et des palmiers creent une ambiance tropicale. "
        "Un petit bassin avec des poissons Koi complete ce petit paradis. "
        "La temperature est agreable et l'humidite rafraichissante."
        ));
}

void Jeu::connecterSalles() {
    salles_[0]->ajouterSortie("nord", salles_[1].get());
    salles_[0]->ajouterSortie("ouest", salles_[2].get());
    salles_[0]->ajouterSortie("est", salles_[3].get());
    salles_[0]->ajouterSortie("sud", salles_[4].get());

    salles_[1]->ajouterSortie("sud", salles_[0].get());
    salles_[2]->ajouterSortie("est", salles_[0].get());
    salles_[3]->ajouterSortie("ouest", salles_[0].get());

    salles_[4]->ajouterSortie("nord", salles_[0].get());
    salles_[4]->ajouterSortie("sud", salles_[5].get());

    salles_[5]->ajouterSortie("nord", salles_[4].get());
    salles_[5]->ajouterSortie("ouest", salles_[6].get());

    salles_[6]->ajouterSortie("est", salles_[5].get());
}

void Jeu::creerObjets() {
    salles_[0]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Livre d'or des visiteurs",
        "Un elegant livre relie en cuir rouge. Les pages sont remplies de signatures de personnalites importantes.",
        std::vector<std::string>{"livre", "or", "visiteurs"},
        "Vous feuilletez le livre d'or. Vous reconnaissez quelques noms celebres!"
        ));

    salles_[0]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Portrait du Maire Marie",
        "Un magnifique portrait a l'huile representant le Maire Marie en tenue officielle, sourire bienveillant.",
        std::vector<std::string>{"portrait", "maire", "marie", "peinture"},
        "Vous admirez le portrait. Le Maire Marie semble vous regarder avec bienveillance."
        ));

    auto objetReveleSecret = std::make_unique<ObjetSimple>(
        "Note secrete",
        "Une note manuscrite: 'La cle du jardin se trouve dans la salle a manger. Cherchez bien!'",
        std::vector<std::string>{"note", "secrete", "papier"},
        "Vous lisez la note secrete attentivement."
        );

    salles_[1]->ajouterObjet(std::make_unique<ObjetRevelateur>(
        "Telephone rouge",
        "Un telephone rouge d'urgence pose sur le bureau. Il semble encore fonctionnel.",
        std::vector<std::string>{"telephone", "rouge", "urgence"},
        "Vous decrochez le telephone. Un compartiment secret s'ouvre dans le bureau, revelant une note!",
        std::move(objetReveleSecret)
        ));

    salles_[1]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Stylo en or massif",
        "Un stylo-plume luxueux en or massif, grave aux initiales M.M.",
        std::vector<std::string>{"stylo", "or", "plume"},
        "Vous prenez le stylo. Il est etonnamment lourd et de grande qualite."
        ));

    auto cleSecrete = std::make_unique<ObjetSimple>(
        "Cle ancienne",
        "Une vieille cle en bronze, ornee de motifs complexes. Elle semble tres ancienne.",
        std::vector<std::string>{"cle", "ancienne", "bronze"},
        "Vous examinez la cle ancienne. A quoi peut-elle bien servir?"
        );

    salles_[2]->ajouterObjet(std::make_unique<ObjetRevelateur>(
        "Livre ancien mysterieux",
        "Un grimoire ancien dont la couverture est decoree de symboles etranges.",
        std::vector<std::string>{"livre", "ancien", "grimoire", "mysterieux"},
        "Vous ouvrez le livre ancien. Une cle cachee entre les pages tombe au sol!",
        std::move(cleSecrete)
        ));

    salles_[2]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Chandelier en argent",
        "Un grand chandelier baroque en argent massif, orne de cristaux.",
        std::vector<std::string>{"chandelier", "argent", "cristaux"},
        "Vous touchez le chandelier. Il est d'une beaute extraordinaire."
        ));

    salles_[3]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Bouteille de champagne millesime",
        "Une bouteille de champagne rare, millesime 1995, dans un seau a glace en argent.",
        std::vector<std::string>{"bouteille", "champagne", "millesime"},
        "Vous observez la bouteille. Un vrai tresor pour les connaisseurs!"
        ));

    salles_[3]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Cloche de service",
        "Une petite cloche en laiton doree, utilisee pour appeler le personnel.",
        std::vector<std::string>{"cloche", "service", "laiton"},
        "Vous agitez la cloche. *Ding ding!* Le son cristallin resonne dans la piece."
        ));

    auto partitionSecrete = std::make_unique<ObjetSimple>(
        "Partition secrete",
        "Une partition musicale ancienne intitulee 'Melodie du Jardin Cache'.",
        std::vector<std::string>{"partition", "secrete", "melodie"},
        "Vous lisez la partition. Les notes semblent raconter une histoire..."
        );

    salles_[4]->ajouterObjet(std::make_unique<ObjetRevelateur>(
        "Piano a queue",
        "Un magnifique piano a queue Steinway noir, parfaitement accorde.",
        std::vector<std::string>{"piano", "queue", "steinway"},
        "Vous jouez quelques notes sur le piano. Une partition cachee sous le clavier se revele!",
        std::move(partitionSecrete)
        ));

    salles_[4]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Cheminee en marbre",
        "Une imposante cheminee en marbre blanc avec des sculptures elaborees.",
        std::vector<std::string>{"cheminee", "marbre", "feu"},
        "Vous examinez la cheminee. Les cendres sont encore tiedes."
        ));

    salles_[5]->ajouterObjet(std::make_unique<ObjetCle>(
        "Cle du jardin",
        "Une belle cle en fer forge, decoree de motifs floraux. Une etiquette indique 'Jardin d'Hiver'.",
        std::vector<std::string>{"cle", "jardin", "fer"},
        "Vous utilisez la cle du jardin. *CLIC!* Vous entendez un mecanisme s'activer. Une nouvelle porte s'ouvre vers l'EST!",
        salles_[7].get(),
        "est"
        ));

    salles_[5]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Carafe en cristal",
        "Une carafe en cristal de Baccarat remplie d'eau fraiche, avec des verres assortis.",
        std::vector<std::string>{"carafe", "cristal", "baccarat"},
        "Vous prenez la carafe. Le cristal refracte la lumiere en mille eclats."
        ));

    salles_[6]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Set de couteaux de chef",
        "Une collection de couteaux japonais professionnels dans un etui en bois.",
        std::vector<std::string>{"couteaux", "chef", "japonais"},
        "Vous admirez les couteaux. Ils sont d'une qualite exceptionnelle et parfaitement affutes."
        ));

    salles_[6]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Livre de recettes du Maire",
        "Le livre de recettes personnel du Maire Marie, rempli de notes manuscrites.",
        std::vector<std::string>{"livre", "recettes", "cuisine"},
        "Vous feuilletez le livre de recettes. Certaines recettes semblent absolument delicieuses!"
        ));

    salles_[7]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Orchidee rare",
        "Une orchidee bleue extremement rare, dans un pot en porcelaine fine.",
        std::vector<std::string>{"orchidee", "rare", "bleue", "fleur"},
        "Vous observez l'orchidee. Sa beaute est hypnotisante."
        ));

    salles_[7]->ajouterObjet(std::make_unique<ObjetSimple>(
        "Coffret a bijoux cache",
        "Un petit coffret en bois precieux dissimule derriere les plantes.",
        std::vector<std::string>{"coffret", "bijoux", "cache", "bois"},
        "Vous ouvrez le coffret. Il contient des bijoux anciens d'une valeur inestimable!"
        ));
}

void Jeu::deplacer(const std::string& direction) {
    std::string directionNormalisee = normaliserDirection(direction);

    if (salleActuelle_ && directionDisponible(directionNormalisee)) {
        salleActuelle_ = salleActuelle_->getSalleDirection(directionNormalisee);
    }
}

bool Jeu::directionDisponible(const std::string& direction) const {
    std::string directionNormalisee = normaliserDirection(direction);
    return salleActuelle_ && salleActuelle_->aSortie(directionNormalisee);
}

std::string Jeu::getNomSalleActuelle() const {
    return salleActuelle_ ? salleActuelle_->getNom() : "";
}

std::string Jeu::getDescriptionSalleActuelle() const {
    return salleActuelle_ ? salleActuelle_->getDescription() : "";
}

std::map<std::string, std::string> Jeu::getSortiesDisponibles() const {
    std::map<std::string, std::string> sorties;
    if (salleActuelle_) {
        for (const auto& [direction, salle] : salleActuelle_->getSorties()) {
            sorties[direction] = salle->getNom();
        }
    }
    return sorties;
}

std::string Jeu::normaliserDirection(const std::string& direction) const {
    std::string dir = direction;
    std::transform(dir.begin(), dir.end(), dir.begin(), ::tolower);

    if (dir == "n" || dir == "north") return "nord";
    if (dir == "s" || dir == "south") return "sud";
    if (dir == "e" || dir == "east") return "est";
    if (dir == "o" || dir == "w" || dir == "west") return "ouest";

    return dir;
}

} // namespace Model
