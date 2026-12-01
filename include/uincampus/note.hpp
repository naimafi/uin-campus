
#pragma once

#include "uincampus/regles.hpp"

namespace uin
{
    /// Note sur 20.
    /// Invariant : noteMin <= valeur() <= noteMax.
    /// Objet valeur immuable.
    class Note
    {
    public:
        /// Construit une note sur 20.
        explicit Note(double valeur);

        /// Construit une note sur 20 a partir d'un autre bareme.
        /// Exemple : 45 sur 60 donne 15 sur 20.
        [[nodiscard]] static Note depuisBareme(
            double valeur,
            double bareme
        );

        [[nodiscard]] double valeur() const
        {
            return valeur_;
        }

        [[nodiscard]] bool estValidante() const
        {
            return valeur_ >= seuilValidation;
        }

        [[nodiscard]] Mention mention() const
        {
            return mentionPour(valeur_);
        }

    private:
        double valeur_;
    };
}

