
#include "uincampus/uincampus.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <iostream>
#include <string>
#include <utility>

namespace
{
    void afficherReleve(const uin::Etudiant& etudiant)
    {
        std::cout << std::format("\n{:=<72}\n", "");

        std::cout << std::format(
            "Releve de notes - {} ({})\n",
            etudiant.nomComplet(),
            etudiant.matricule()
        );

        std::cout << std::format("{:=<72}\n", "");

        std::cout << std::format(
            "{:<8} {:<30} {:>5} {:>8} {:>6} {}\n",
            "Code", "Intitule", "Coef",
            "Credits", "Note", "Statut"
        );

        std::cout << std::format("{:-<72}\n", "");

        for (const auto& [ue, note] : etudiant.resultats())
        {
            std::cout << std::format(
                "{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}\n",
                ue.code(),
                ue.intitule(),
                ue.coefficient(),
                ue.credits(),
                note.valeur(),
                note.estValidante() ? "Validee" : "Non validee"
            );
        }

        std::cout << std::format("{:-<72}\n", "");

        if (etudiant.aDesResultats())
        {
            std::cout << std::format(
                "Moyenne : {:.2f}   Credits : {} / {}   Mention : {}\n",
                etudiant.moyenne(),
                etudiant.creditsObtenus(),
                etudiant.creditsInscrits(),
                uin::libelle(etudiant.mention())
            );
        }
    }

    [[nodiscard]] uin::UE saisirUE(int numero)
    {
        std::cout << std::format("\nUE {}\n", numero);

        std::string code =
            uin::lireTexteNonVide(" Code : ");

        std::string intitule =
            uin::lireTexteNonVide(" Intitule : ");

        const int credits =
            uin::lireEntier(" Credits (1 a 30) : ", 1, 30);

        const int coefficient =
            uin::lireEntier(
                " Coefficient (1 a 10, 0 = egal aux credits) : ",
                0,
                10
            );

        if (coefficient == 0)
        {
            return uin::UE{
                std::move(code),
                std::move(intitule),
                credits
            };
        }

        return uin::UE{
            std::move(code),
            std::move(intitule),
            credits,
            static_cast<double>(coefficient)
        };
    }
}

int main()
{
    try
    {
        std::cout << std::format(
            "UIN-Campus {} - Releve d'un etudiant\n\n",
            uin::version()
        );

        // Construction avec des initialiseurs designes.
        uin::Etudiant etudiant{{
            .matricule = uin::lireTexteNonVide("Matricule : "),
            .nom = uin::lireTexteNonVide("Nom : "),
            .prenom = uin::lireTexteNonVide("Prenom : ")
        }};

        const int nbUE =
            uin::lireEntier("Nombre d'UE (1 a 30) : ", 1, 30);

        for (int i{1}; i <= nbUE; ++i)
        {
            const uin::UE ue = saisirUE(i);

            etudiant.enregistrerResultat(
                ue,
                uin::Note{uin::lireNote(" Note : ")}
            );
        }

        afficherReleve(etudiant);
    }
    catch (const std::exception& e)
    {
        std::cerr << std::format(
            "Erreur : {}\n", e.what()
        );

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
