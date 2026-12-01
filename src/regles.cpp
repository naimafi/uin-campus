
#include "uincampus/regles.hpp"

namespace uin
{
    Mention mentionPour(double moyenne)
    {
        if (moyenne < 10.0)
        {
            return Mention::Ajourne;
        }
        else if (moyenne < 12.0)
        {
            return Mention::Passable;
        }
        else if (moyenne < 14.0)
        {
            return Mention::AssezBien;
        }
        else if (moyenne < 16.0)
        {
            return Mention::Bien;
        }
        else
        {
            return Mention::TresBien;
        }
    }

    std::string_view libelle(Mention mention)
    {
        switch (mention)
        {
            case Mention::Ajourne:
                return "Ajourne";

            case Mention::Passable:
                return "Passable";

            case Mention::AssezBien:
                return "Assez bien";

            case Mention::Bien:
                return "Bien";

            case Mention::TresBien:
                return "Tres bien";
        }

        return "Inconnue";
    }

    bool estNoteValide(double valeur)
    {
        return valeur >= noteMin && valeur <= noteMax;
    }
}
