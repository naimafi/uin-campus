
#pragma once

#include <string>

namespace uin
{
    /// Unite d'enseignement.
    /// Invariants : code et intitule non vides ;
    /// credits > 0 ; coefficient > 0.
    class UE
    {
    public:
        /// Constructeur principal.
        UE(
            std::string code,
            std::string intitule,
            int credits,
            double coefficient
        );

        /// Constructeur deleguant.
        /// Le coefficient est egal au nombre de credits.
        UE(
            std::string code,
            std::string intitule,
            int credits
        );

        [[nodiscard]] const std::string& code() const
        {
            return code_;
        }

        [[nodiscard]] const std::string& intitule() const
        {
            return intitule_;
        }

        [[nodiscard]] int credits() const
        {
            return credits_;
        }

        [[nodiscard]] double coefficient() const
        {
            return coefficient_;
        }

    private:
        std::string code_;
        std::string intitule_;
        int credits_;
        double coefficient_;
    };
}
