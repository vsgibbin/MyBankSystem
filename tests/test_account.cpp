#include <catch2/catch_test_macros.hpp>
#include <bank/account.hpp>

TEST_CASE("Accounts can be manipulated safely", "[account]")
{
    bank::Account my_account(100.0, 50.0, "Vitor", "vitor_user", "vitor_pass");

    SECTION("Initial balance is set correctly")
    {
        REQUIRE(my_account.get_balance() == 100.0);
        REQUIRE(my_account.get_credit_limit() == 50.0);
        REQUIRE(my_account.get_owner_name() == "Vitor");
        REQUIRE(my_account.is_blocked() == false);
    }

    SECTION("Depositing money increases balance")
    {
        REQUIRE(my_account.deposit(50.0) == true);
        REQUIRE(my_account.get_balance() == 150.0);
    }

    SECTION("Withdrawing money decreases balance")
    {
        REQUIRE(my_account.withdraw(30.0) == true);
        REQUIRE(my_account.get_balance() == 70.0);
    }

    SECTION("Using credit limit for withdrawal")
    {
        // Tem 100 de saldo + 50 de limite = consegue sacar 130
        REQUIRE(my_account.withdraw(130.0) == true);
        REQUIRE(my_account.get_balance() == -30.0); // Saldo fica negativo
    }

    SECTION("Cannot withdraw beyond available funds and limit")
    {
        // Tentar sacar 161 (passa dos 150 totais disponíveis)
        REQUIRE(my_account.withdraw(161.0) == false);
        REQUIRE(my_account.get_balance() == 100.0); // Saldo continua intacto
    }

    SECTION("Account blocking works and prevents operations")
    {
        REQUIRE(my_account.block_account() == true);
        REQUIRE(my_account.is_blocked() == true);

        // Operações devem falhar na conta bloqueada
        REQUIRE(my_account.deposit(50.0) == false);
        REQUIRE(my_account.withdraw(50.0) == false);
    }
}