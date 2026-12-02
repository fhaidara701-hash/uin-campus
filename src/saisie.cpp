#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace uin {
namespace {

struct EntierLu {
    bool valide{false};
    int valeur{0};
};

struct ReelLu {
    bool valide{false};
    double valeur{0.0};
};

std::string lireLigne(std::string_view invite) {
    std::cout << invite;
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        throw std::runtime_error("fin de l'entrée standard");
    }
    return ligne;
}

[[nodiscard]] EntierLu versEntier(const std::string& texte) {
    std::istringstream flux{texte};
    int valeur{};
    char reste{};
    const bool valide = (flux >> valeur) && !(flux >> reste);
    return {valide, valeur};
}

[[nodiscard]] ReelLu versReel(std::string texte) {
    for (char& c : texte) {
        if (c == ',') {
            c = '.';
        }
    }
    std::istringstream flux{texte};
    double valeur{};
    char reste{};
    const bool valide = (flux >> valeur) && !(flux >> reste);
    return {valide, valeur};
}

} // namespace

std::string lireTexte(std::string_view invite) {
    return lireLigne(invite);
}

int lireEntier(std::string_view invite, int min, int max) {
    if (min > max) {
        throw std::invalid_argument("lireEntier(): limites invalides");
    }
    while (true) {
        const auto [valide, valeur] = versEntier(lireLigne(invite));
        if (!valide) {
            std::cout << "Saisie invalide : entrez un nombre entier.\n";
        } else if (valeur < min || valeur > max) {
            std::cout << "La valeur doit être comprise entre "
                      << min << " et " << max << ".\n";
        } else {
            return valeur;
        }
    }
}

double lireNote(std::string_view invite) {
    while (true) {
        const auto [valide, note] = versReel(lireLigne(invite));
        if (!valide) {
            std::cout << "Saisie invalide : entrez un nombre (ex. 12.5 ou 12,5).\n";
        } else if (!estNoteValide(note)) {
            std::cout << "La note doit être comprise entre "
                      << noteMin << " et " << noteMax << ".\n";
        } else {
            return note;
        }
    }
}

std::string lireTexteNonVide(std::string_view invite)
{
    while (true) {
        std::string ligne = lireLigne(invite);
        if (ligne.find_first_not_of(" \t\r\n\f\v") != std::string::npos) {
            return ligne;
        }
        std::cout << "Ce champ est obligatoire.\n";
    }
}

} // namespace uin
