#include <catch2/catch_test_macros.hpp>
#include <bank/bank_service.hpp>

TEST_CASE("BankService manages accounts and transfers successfully", "[bank_service]")
{
    bank::BankService bank_service;

    // Criando duas contas para os testes
    REQUIRE(bank_service.create_account(500.0, 100.0, "Vitor", "vitor_user", "vitor_pass") == true);
    REQUIRE(bank_service.create_account(200.0, 0.0, "Pedro", "pedro_user", "pedro_pass") == true);

    SECTION("Successful transfer between accounts")
    {
        // Transfere 150 de Vitor(1) para Pedro(2)
        REQUIRE(bank_service.transfer(1, 2, 150.0) == true);

        // Verifica se os saldos foram alterados corretamente
        auto acc_from = bank_service.get_account(1);
        auto acc_to = bank_service.get_account(2);

        REQUIRE(acc_from != std::nullopt);
        REQUIRE(acc_to != std::nullopt);
        REQUIRE(acc_from->get_balance() == 350.0); // 500 - 150
        REQUIRE(acc_to->get_balance() == 350.0);   // 200 + 150
    }

    SECTION("Transfer fails if origin has insufficient funds")
    {
        // Tentar transferir 700 (Vitor só tem 500 saldo + 100 limite = 600 max)
        REQUIRE(bank_service.transfer(1, 2, 700.0) == false);

        // Saldos devem continuar intactos
        REQUIRE(bank_service.get_account(1)->get_balance() == 500.0);
        REQUIRE(bank_service.get_account(2)->get_balance() == 200.0);
    }

    SECTION("Transfer fails when transferring to the same account")
    {
        REQUIRE(bank_service.transfer(1, 1, 50.0) == false);
        REQUIRE(bank_service.get_account(1)->get_balance() == 500.0);
    }

    SECTION("Transfer fails if any account does not exist")
    {
        // ID 9999 não existe
        REQUIRE(bank_service.transfer(1, 9999, 50.0) == false);
        REQUIRE(bank_service.transfer(9999, 2, 50.0) == false);
    }
}