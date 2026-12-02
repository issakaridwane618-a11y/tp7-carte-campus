// main.cpp - programme de démonstration du TP 7
#include "carte_campus.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <iostream>
#include <string>

namespace {

void afficherHistorique(const CarteCampus& carte)
{
    std::cout << std::format("\nHistorique de la carte {} (matricule {}) :\n",
                             carte.numero(), carte.matricule());
    for (const Operation& op : carte.historique()) {
        const std::int64_t signe =
            (op.type == TypeOperation::Recharge) ? op.montant : -op.montant;
        std::cout << std::format("  {:<14} {:>+8} F   solde {:>7} F\n",
                                 op.libelle, signe, op.soldeApres);
    }
}

// Exécute une opération qui doit échouer et affiche l'erreur interceptée.
template <typename Fonction>
void essayer(const std::string& titre, Fonction&& f)
{
    try {
        f();
        std::cout << std::format("[{}] aucune erreur (inattendu)\n", titre);
    } catch (const std::exception& e) {
        std::cout << std::format("[{}] erreur interceptee : {}\n", titre, e.what());
    }
}

}  // namespace

int main()
{
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};

        carte.recharger(5'000);

        if (!carte.payer(1'500, "Cafeteria")) {
            std::cout << "Paiement refuse\n";
        }
        if (!carte.payer(4'000, "Reprographie")) {
            std::cout << std::format("Paiement de 4 000 F refuse : solde insuffisant ({} F)\n",
                                     carte.solde());
        }

        afficherHistorique(carte);

        std::cout << "\n--- Cas d'erreur ---\n";
        essayer("montant negatif", [&] { carte.recharger(-200); });
        essayer("montant nul", [&] { (void)carte.payer(0, "Test"); });
        essayer("matricule vide", [] { CarteCampus c{"C-1", ""}; });

        carte.bloquer();
        std::cout << std::format("\nCarte bloquee : {}\n", carte.estBloquee() ? "oui" : "non");
        essayer("recharge sur carte bloquee", [&] { carte.recharger(1'000); });
        essayer("paiement sur carte bloquee", [&] { (void)carte.payer(500, "Cafeteria"); });

        carte.debloquer();
        carte.recharger(1'000);
        std::cout << std::format("\nCarte debloquee, apres recharge de 1 000 F : solde = {} F\n",
                                 carte.solde());
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
