// tests.cpp - tests automatiques de CarteCampus (sans bibliothèque externe)
#include "carte_campus.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace {
int echecs = 0;

void verifier(bool condition, const char* description)
{
    if (condition) {
        std::cout << "[OK]     " << description << '\n';
    } else {
        std::cout << "[ECHEC]  " << description << '\n';
        ++echecs;
    }
}

template <typename Exception, typename Fonction>
bool leve(Fonction&& f)
{
    try {
        f();
    } catch (const Exception&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}
}  // namespace

int main()
{
    verifier(leve<std::invalid_argument>([] { CarteCampus c{"", "M1"}; }), "numero vide refuse");
    verifier(leve<std::invalid_argument>([] { CarteCampus c{"C1", ""}; }), "matricule vide refuse");

    CarteCampus c{"C-1", "M-1"};
    verifier(c.solde() == 0, "solde initial = 0");
    verifier(!c.estBloquee(), "carte non bloquee au depart");

    c.recharger(5'000);
    verifier(c.solde() == 5'000, "recharge de 5000 -> solde 5000");
    verifier(c.payer(1'500, "Cafeteria"), "paiement de 1500 accepte");
    verifier(c.solde() == 3'500, "solde = 3500 apres paiement");
    verifier(!c.payer(4'000, "Reprographie"), "paiement de 4000 refuse (solde insuffisant)");
    verifier(c.solde() == 3'500, "solde inchange apres refus");
    verifier(c.payer(3'500, "Tout"), "paiement du solde exact accepte");
    verifier(c.solde() == 0, "solde = 0 (jamais negatif)");

    verifier(c.historique().size() == 3, "historique : 3 operations (le refus n'est pas enregistre)");
    verifier(c.historique().back().soldeApres == c.solde(), "dernier soldeApres == solde courant");

    verifier(leve<std::invalid_argument>([&] { c.recharger(0); }), "recharge de 0 -> exception");
    verifier(leve<std::invalid_argument>([&] { c.recharger(-10); }), "recharge negative -> exception");
    verifier(leve<std::invalid_argument>([&] { (void)c.payer(-5, "x"); }), "paiement negatif -> exception");

    c.bloquer();
    verifier(c.estBloquee(), "carte bloquee");
    verifier(leve<std::logic_error>([&] { c.recharger(100); }), "recharge refusee si bloquee");
    verifier(leve<std::logic_error>([&] { (void)c.payer(100, "x"); }), "paiement refuse si bloquee");
    c.debloquer();
    c.recharger(100);
    verifier(c.solde() == 100, "recharge possible apres deblocage");

    std::int64_t somme = 0;
    for (const Operation& op : c.historique()) {
        somme += (op.type == TypeOperation::Recharge) ? op.montant : -op.montant;
    }
    verifier(somme == c.solde(), "solde == recharges - paiements");

    std::cout << (echecs == 0 ? "\nTous les tests passent.\n" : "\nDes tests ont echoue.\n");
    return echecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
