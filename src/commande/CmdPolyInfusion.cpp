#include <stdexcept>
#include "../../include/commande/CmdPolyInfusion.h"
#include "../../include/fabrique/FabriqueCompact.h"
#include "../../include/fabrique/FabriquePro.h"

namespace CMD
{

    CmdPolyInfusion::CmdPolyInfusion(const std::string &modele) : modele_(modele) {}

    CmdPolyInfusion::~CmdPolyInfusion() = default;

    // Variable statique locale : évite les problèmes d'ordre d'initialisation.
    std::map<std::string, CmdPolyInfusion::CreateurFabrique> &CmdPolyInfusion::registre()
    {
        static std::map<std::string, CreateurFabrique> modeles = {
            {"compact", []
             { return std::make_unique<Fabrique::FabriqueCompact>(); }},
            {"pro", []
             { return std::make_unique<Fabrique::FabriquePro>(); }}};
        return modeles;
    }

    void CmdPolyInfusion::enregistrerModele(const std::string &modele, CreateurFabrique createur)
    {
        if (!createur)
            throw std::invalid_argument("Erreur : créateur de fabrique invalide.");
        registre()[modele] = std::move(createur);
    }

    std::string CmdPolyInfusion::modelesDisponibles()
    {
        std::string liste;
        for (const auto &[nom, createur] : registre())
        {
            if (!liste.empty())
                liste += "|";
            liste += nom;
        }
        return liste;
    }

    std::unique_ptr<Fabrique::FabriqueSysteme> CmdPolyInfusion::creerFabrique() const
    {
        const auto it = registre().find(modele_);
        if (it == registre().end())
            throw std::invalid_argument("Erreur : modèle inconnu. Utilisation : PolyInfusion <" + modelesDisponibles() + ">.");

        return it->second();
    }

    std::unique_ptr<Machine::Systeme> CmdPolyInfusion::creerSysteme() const
    {
        return creerFabrique()->creerSysteme();
    }

    void CmdPolyInfusion::executer(Machine::Systeme *sys)
    {
        if (sys != nullptr)
            throw std::logic_error("Erreur : la machine est déjà démarrée.");
    }

} // namespace CMD