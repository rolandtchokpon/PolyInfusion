#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include "Commande.h"
#include "../fabrique/FabriqueSysteme.h"

namespace CMD
{

    // Commande de démarrage « PolyInfusion <modèle> » : elle détermine la fabrique
    // du modèle demandé, puis s'en sert pour fabriquer le système.
    class CmdPolyInfusion : public Commande
    {
    public:
        // Fonction qui crée la fabrique d'un modèle.
        using CreateurFabrique = std::function<std::unique_ptr<Fabrique::FabriqueSysteme>()>;

        explicit CmdPolyInfusion(const std::string &modele);
        ~CmdPolyInfusion();

        // Enregistre un modèle : ajouter un modèle = enregistrer sa fabrique,
        // sans modifier la logique de creerFabrique().
        static void enregistrerModele(const std::string &modele, CreateurFabrique createur);

        // Liste des modèles connus, sous la forme « compact|pro ».
        static std::string modelesDisponibles();

        // Détermine la fabrique à utiliser selon le modèle ; lance std::invalid_argument si le modèle est inconnu.
        std::unique_ptr<Fabrique::FabriqueSysteme> creerFabrique() const;

        // Fabrique le système du modèle (le message de démarrage est affiché par Systeme).
        std::unique_ptr<Machine::Systeme> creerSysteme() const;

        // La machine existe déjà : le démarrage n'a plus de sens.
        virtual void executer(Machine::Systeme *sys) override;

    private:
        // Registre modèle -> créateur de fabrique (initialisé à la première utilisation).
        static std::map<std::string, CreateurFabrique> &registre();

        std::string modele_;
    };

} // namespace CMD