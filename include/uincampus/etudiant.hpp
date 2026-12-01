
#pragma once

#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <initializer_list>
#include <string>
#include <vector>

namespace uin
{
    /// Identite civile d'un etudiant.
    /// Agregat a initialiser avec des initialiseurs designes.
    struct Identite
    {
        std::string matricule;
        std::string nom;
        std::string prenom;
    };

    /// Note obtenue par un etudiant dans une UE.
    struct ResultatUE
    {
        UE ue;
        Note note;
    };

    /// Etudiant inscrit a l'UIN.
    class Etudiant
    {
    public:
        /// Constructeur a partir d'une identite.
        explicit Etudiant(Identite identite);

        /// Constructeur a partir d'une identite et de premiers resultats.
        Etudiant(
            Identite identite,
            std::initializer_list<ResultatUE> resultats
        );

        [[nodiscard]] const std::string& matricule() const
        {
            return identite_.matricule;
        }

        [[nodiscard]] const std::string& nom() const
        {
            return identite_.nom;
        }

        [[nodiscard]] const std::string& prenom() const
        {
            return identite_.prenom;
        }

        [[nodiscard]] std::string nomComplet() const;

        void enregistrerResultat(const UE& ue, Note note);

        [[nodiscard]] const std::vector<ResultatUE>& resultats() const
        {
            return resultats_;
        }

        [[nodiscard]] bool aDesResultats() const
        {
            return !resultats_.empty();
        }

        [[nodiscard]] double moyenne() const;

        [[nodiscard]] int creditsObtenus() const;

        [[nodiscard]] int creditsInscrits() const;

        [[nodiscard]] Mention mention() const;

    private:
        Identite identite_;
        std::vector<ResultatUE> resultats_;
    };
}
