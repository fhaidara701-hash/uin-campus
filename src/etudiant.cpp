#include "uincampus/etudiant.hpp"

#include "uincampus/calculs.hpp"

#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace uin {

Etudiant::Etudiant(Identite identite)
    : identite_{std::move(identite)}
{
    const auto estVide = [](const std::string& texte) {
        return texte.find_first_not_of(" \t\r\n\f\v") == std::string::npos;
    };
    if (estVide(identite_.matricule)) {
        throw std::invalid_argument("Étudiant : le matricule est obligatoire");
    }
    if (estVide(identite_.nom) || estVide(identite_.prenom)) {
        throw std::invalid_argument("Étudiant : le nom et le prénom sont obligatoires");
    }
}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant{std::move(identite)}
{
    for (const ResultatUE& resultat : resultats) {
        enregistrerResultat(resultat.ue, resultat.note);
    }
}

std::string Etudiant::nomComplet() const
{
    return identite_.prenom + " " + identite_.nom;
}

void Etudiant::enregistrerResultat(const UE& ue, Note note)
{
    for (ResultatUE& resultat : resultats_) {
        if (resultat.ue.code() == ue.code()) {
            resultat.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{ue, note});
}

double Etudiant::moyenne() const
{
    std::vector<double> notes;
    std::vector<double> coefficients;
    notes.reserve(resultats_.size());
    coefficients.reserve(resultats_.size());
    for (const auto& [ue, note] : resultats_) {
        notes.push_back(note.valeur());
        coefficients.push_back(ue.coefficient());
    }
    return uin::moyenne(notes, coefficients);
}

int Etudiant::creditsObtenus() const
{
    int total{0};
    for (const auto& [ue, note] : resultats_) {
        if (note.estValidante()) {
            if (total > std::numeric_limits<int>::max() - ue.credits()) {
                throw std::overflow_error("Étudiant : total de crédits trop élevé");
            }
            total += ue.credits();
        }
    }
    return total;
}

int Etudiant::creditsInscrits() const
{
    int total{0};
    for (const auto& resultat : resultats_) {
        if (total > std::numeric_limits<int>::max() - resultat.ue.credits()) {
            throw std::overflow_error("Étudiant : total de crédits trop élevé");
        }
        total += resultat.ue.credits();
    }
    return total;
}

Mention Etudiant::mention() const
{
    return mentionPour(moyenne());
}

} // namespace uin
