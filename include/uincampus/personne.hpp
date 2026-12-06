
#pragma once

#include <string>
#include <string_view>

namespace uin
{
    struct EtatCivil
    {
        std::string nom;
        std::string prenom;
    };

    // Classe de base abstraite.
    class Personne
    {
    public:
        // Destructeur virtuel obligatoire.
        virtual ~Personne() = default;

        [[nodiscard]] const std::string& nom() const
        {
            return etatCivil_.nom;
        }

        [[nodiscard]] const std::string& prenom() const
        {
            return etatCivil_.prenom;
        }

        // Nom complet selon le type reel de la personne.
        [[nodiscard]] virtual std::string nomComplet() const;

        // Chaque classe derivee doit definir son statut.
        [[nodiscard]] virtual std::string_view statut() const = 0;

    protected:
        explicit Personne(EtatCivil etatCivil);

        // Operations protegees pour eviter le decoupage.
        Personne(const Personne&) = default;
        Personne& operator=(const Personne&) = default;

        Personne(Personne&&) noexcept = default;
        Personne& operator=(Personne&&) noexcept = default;

        static void verifierNonVide(
            std::string_view valeur,
            std::string_view description
        );

    private:
        EtatCivil etatCivil_;
    };
}
