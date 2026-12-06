
#include "uincampus/uincampus.hpp"

#include <cstdlib>
#include <cstddef>
#include <exception>
#include <format>
#include <iostream>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
    // Structure associant une UE a son mode d'evaluation.
    struct UEPlanifiee
    {
        uin::UE ue;
        std::unique_ptr<uin::ModeEvaluation> evaluation;
    };

    // Lecture d'un caractere UTF-8.
    [[nodiscard]] bool lireCodePoint(
        const std::string& texte,
        std::size_t& position,
        unsigned int& code
    )
    {
        if (position >= texte.size())
        {
            return false;
        }

        const auto premier =
            static_cast<unsigned char>(texte[position]);

        std::size_t longueur = 0;

        if (premier < 0x80)
        {
            code = premier;
            longueur = 1;
        }
        else if ((premier & 0xE0) == 0xC0)
        {
            code = premier & 0x1F;
            longueur = 2;
        }
        else if ((premier & 0xF0) == 0xE0)
        {
            code = premier & 0x0F;
            longueur = 3;
        }
        else if ((premier & 0xF8) == 0xF0)
        {
            code = premier & 0x07;
            longueur = 4;
        }
        else
        {
            return false;
        }

        if (position + longueur > texte.size())
        {
            return false;
        }

        for (std::size_t i = 1; i < longueur; ++i)
        {
            const auto octet =
                static_cast<unsigned char>(texte[position + i]);

            if ((octet & 0xC0) != 0x80)
            {
                return false;
            }

            code = (code << 6) | (octet & 0x3F);
        }

        position += longueur;

        return true;
    }

    // Verification des lettres.
    [[nodiscard]] bool estLettre(unsigned int c)
    {
        if (c == 0x00D7 || c == 0x00F7)
        {
            return false;
        }

        return
            (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') ||
            (c >= 0x00C0 && c <= 0x02AF) ||
            (c >= 0x1E00 && c <= 0x1EFF);
    }

    // Verification du nom et du prenom.
    [[nodiscard]] bool nomValide(const std::string& valeur)
    {
        bool contientLettre = false;
        std::size_t position = 0;

        while (position < valeur.size())
        {
            unsigned int c{};

            if (!lireCodePoint(valeur, position, c))
            {
                return false;
            }

            if (estLettre(c))
            {
                contientLettre = true;
                continue;
            }

            if (c == ' ' || c == '-' || c == '\'')
            {
                continue;
            }

            return false;
        }

        return contientLettre;
    }

    // Verification de la specialite.
    // Lettres et chiffres autorises, avec au moins une lettre.
    [[nodiscard]] bool specialiteValide(const std::string& valeur)
    {
        bool contientLettre = false;
        std::size_t position = 0;

        while (position < valeur.size())
        {
            unsigned int c{};

            if (!lireCodePoint(valeur, position, c))
            {
                return false;
            }

            if (estLettre(c))
            {
                contientLettre = true;
                continue;
            }

            if ((c >= '0' && c <= '9') ||
                c == ' ' || c == '+' || c == '-' ||
                c == '\'')
            {
                continue;
            }

            return false;
        }

        return contientLettre;
    }

    // Verification de la fonction administrative.
    // Meme regle que les noms : aucun chiffre.
    [[nodiscard]] bool fonctionValide(const std::string& valeur)
    {
        return nomValide(valeur);
    }

    // Saisie d'un nom ou prenom valide.
    [[nodiscard]] std::string saisirNom(std::string_view message)
    {
        while (true)
        {
            std::string valeur =
                uin::lireTexteNonVide(message);

            if (nomValide(valeur))
            {
                return valeur;
            }

            std::cout
                << "Erreur : utilisez uniquement des lettres, "
                << "des espaces, des tirets ou des apostrophes.\n";
        }
    }

    // Saisie d'une specialite valide.
    [[nodiscard]] std::string saisirSpecialite(
        std::string_view message
    )
    {
        while (true)
        {
            std::string valeur =
                uin::lireTexteNonVide(message);

            if (specialiteValide(valeur))
            {
                return valeur;
            }

            std::cout
                << "Erreur : la specialite doit contenir au moins "
                << "une lettre. Lettres, chiffres, espaces, "
                << "+ et - autorises.\n";
        }
    }

    // Saisie d'une fonction valide.
    [[nodiscard]] std::string saisirFonction(
        std::string_view message
    )
    {
        while (true)
        {
            std::string valeur =
                uin::lireTexteNonVide(message);

            if (fonctionValide(valeur))
            {
                return valeur;
            }

            std::cout
                << "Erreur : la fonction ne doit contenir "
                << "aucun chiffre ni symbole interdit.\n";
        }
    }

    // Saisie de l'etat civil.
    [[nodiscard]] uin::EtatCivil saisirEtatCivil()
    {
        return {
            .nom = saisirNom(" Nom : "),
            .prenom = saisirNom(" Prenom : ")
        };
    }

    // Saisie d'une UE.
    [[nodiscard]] uin::UE saisirUE(int numero)
    {
        std::cout << std::format("\nUE {}\n", numero);

        std::string code =
            uin::lireTexteNonVide(" Code : ");

        std::string intitule =
            uin::lireTexteNonVide(" Intitule : ");

        const int credits =
            uin::lireEntier(
                " Credits (1 a 30) : ",
                1,
                30
            );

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

    // Choix du mode d'evaluation.
    [[nodiscard]] std::unique_ptr<uin::ModeEvaluation>
    saisirModeEvaluation()
    {
        std::cout
            << "\nMode d'evaluation :\n"
            << "1. Examen seul\n"
            << "2. Controle continu + examen\n"
            << "3. Moyenne de devoirs\n";

        switch (uin::lireEntier(" Choix (1 a 3) : ", 1, 3))
        {
            case 1:
                return std::make_unique<uin::ExamenSeul>();

            case 2:
            {
                const int pourcentage =
                    uin::lireEntier(
                        " Poids du controle continu en % (10 a 90) : ",
                        10,
                        90
                    );

                return std::make_unique<
                    uin::ControleContinuEtExamen
                >(pourcentage / 100.0);
            }

            default:
            {
                const int nombre =
                    uin::lireEntier(
                        " Nombre de devoirs (2 a 10) : ",
                        2,
                        10
                    );

                return std::make_unique<uin::MoyenneDesDevoirs>(
                    nombre
                );
            }
        }
    }

    // Saisie des notes et calcul de la note finale.
    [[nodiscard]] uin::Note saisirNoteFinale(
        const UEPlanifiee& planifiee
    )
    {
        const auto& [ue, evaluation] = planifiee;

        std::vector<uin::Note> epreuves;

        epreuves.reserve(evaluation->nombreEpreuves());

        for (std::size_t k = 0;
             k < evaluation->nombreEpreuves();
             ++k)
        {
            const std::string invitation = std::format(
                " {} - {} : ",
                ue.code(),
                evaluation->libelleEpreuve(k)
            );

            epreuves.emplace_back(
                uin::lireNote(invitation)
            );
        }

        return evaluation->noteFinale(epreuves);
    }

    // Saisie du grade de l'enseignant.
    [[nodiscard]] uin::Grade saisirGrade()
    {
        std::cout
            << "\nGrades disponibles :\n"
            << "1. Assistant\n"
            << "2. Maitre-assistant\n"
            << "3. Maitre de conferences\n"
            << "4. Professeur\n";

        return static_cast<uin::Grade>(
            uin::lireEntier(" Grade (1 a 4) : ", 1, 4) - 1
        );
    }

    // Affichage d'un signataire.
    void afficherSignataire(
        std::string_view role,
        const uin::Personne& personne
    )
    {
        std::cout << std::format(
            "{:<26}{} ({})\n",
            role,
            personne.nomComplet(),
            personne.statut()
        );
    }

    // Affichage du releve de notes.
    void afficherReleve(
        const uin::Etudiant& etudiant,
        const uin::Enseignant& responsable,
        const uin::Administratif& agent
    )
    {
        std::cout << std::format(
            "\n{:=<72}\n",
            ""
        );

        std::cout << std::format(
            "Releve de notes - {} ({})\n",
            etudiant.nomComplet(),
            etudiant.matricule()
        );

        std::cout << std::format(
            "{:=<72}\n",
            ""
        );

        std::cout << std::format(
            "{:<8} {:<30} {:>5} {:>8} {:>6} {}\n",
            "Code",
            "Intitule",
            "Coef",
            "Credits",
            "Note",
            "Statut"
        );

        std::cout << std::format(
            "{:-<72}\n",
            ""
        );

        for (const auto& [ue, note] : etudiant.resultats())
        {
            std::cout << std::format(
                "{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}\n",
                ue.code(),
                ue.intitule(),
                ue.coefficient(),
                ue.credits(),
                note.valeur(),
                note.estValidante()
                    ? "Validee"
                    : "Non validee"
            );
        }

        std::cout << std::format(
            "{:-<72}\n",
            ""
        );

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

        std::cout << std::format(
            "{:-<72}\n",
            ""
        );

        afficherSignataire(
            "Visa du responsable :",
            responsable
        );

        afficherSignataire(
            "Etabli par :",
            agent
        );
    }

    // Affichage de l'annuaire polymorphe.
    void afficherAnnuaire(
        std::span<const uin::Personne* const> personnes
    )
    {
        std::cout << std::format(
            "\n{:=<64}\n",
            ""
        );

        std::cout << std::format(
            "Annuaire ({} personnes)\n",
            personnes.size()
        );

        std::cout << std::format(
            "{:=<64}\n",
            ""
        );

        for (const uin::Personne* personne : personnes)
        {
            std::cout << std::format(
                "{:<30}{}\n",
                personne->statut(),
                personne->nomComplet()
            );
        }
    }
}

// Programme principal.
int main()
{
    try
    {
        std::cout << std::format(
            "UIN-Campus {} - Gestion academique\n\n",
            uin::version()
        );

        // 1. Programme du semestre.
        const int nbUE =
            uin::lireEntier(
                "Nombre d'UE du semestre (1 a 30) : ",
                1,
                30
            );

        std::vector<UEPlanifiee> programme;

        programme.reserve(static_cast<std::size_t>(nbUE));

        for (int i = 1; i <= nbUE; ++i)
        {
            uin::UE ue = saisirUE(i);

            auto evaluation = saisirModeEvaluation();

            programme.push_back(
                UEPlanifiee{
                    std::move(ue),
                    std::move(evaluation)
                }
            );
        }

        // Affichage du programme.
        std::cout << "\nPROGRAMME DU SEMESTRE\n";

        for (const auto& [ue, evaluation] : programme)
        {
            std::cout << std::format(
                " {:<8} {:<30} {}\n",
                ue.code(),
                ue.intitule(),
                evaluation->description()
            );
        }

        // 2. Saisie de l'etudiant.
        std::cout << "\nIDENTITE DE L'ETUDIANT\n";

        uin::Etudiant etudiant{{
            .matricule =
                uin::lireTexteNonVide("Matricule : "),
            .nom =
                saisirNom("Nom : "),
            .prenom =
                saisirNom("Prenom : ")
        }};

        // Saisie des notes.
        std::cout << "\nNOTES DE L'ETUDIANT\n";

        for (const UEPlanifiee& planifiee : programme)
        {
            etudiant.enregistrerResultat(
                planifiee.ue,
                saisirNoteFinale(planifiee)
            );
        }

        // 3. Responsable pedagogique.
        std::cout << "\nRESPONSABLE PEDAGOGIQUE\n";

        uin::EtatCivil etatCivilResponsable =
            saisirEtatCivil();

        const uin::Grade grade = saisirGrade();

        const uin::Enseignant responsable{
            std::move(etatCivilResponsable),
            grade,
            saisirSpecialite(" Specialite : ")
        };

        // 4. Agent de scolarite.
        std::cout << "\nAGENT DE SCOLARITE\n";

        const uin::Administratif agent{
            saisirEtatCivil(),
            "Scolarite",
            saisirFonction(" Fonction : ")
        };

        // 5. Affichage du releve.
        afficherReleve(
            etudiant,
            responsable,
            agent
        );

        // 6. Annuaire polymorphe.
        std::vector<const uin::Personne*> annuaire{
            &responsable,
            &agent,
            &etudiant
        };

        afficherAnnuaire(annuaire);
    }
    catch (const std::exception& e)
    {
        std::cerr << std::format(
            "Erreur : {}\n",
            e.what()
        );

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
