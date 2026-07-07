#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include "bank/bank_service.hpp"
#include "bank/session_manager.hpp"

using json = nlohmann::json;

bank::BankService bank_service;
bank::SessionManager &session_manager = bank::SessionManager::get_instance();

void show_guest_menu()
{
    std::cout << "\n=================================\n";
    std::cout << "       INTERACTIVE DEV-BANK        \n";
    std::cout << "=================================\n";
    std::cout << "1. Log in to account\n";
    std::cout << "2. Create new account\n";
    std::cout << "0. Exit system\n";
    std::cout << "=================================\n";
    std::cout << "Choose an option: ";
}

void show_client_menu()
{
    std::cout << "\n=================================\n";
    std::cout << "       INTERACTIVE DEV-BANK        \n";
    std::cout << "=================================\n";
    std::cout << "1. Consult my balance & data\n";
    std::cout << "2. Transfer Money\n";
    std::cout << "3. View Transaction History\n";
    std::cout << "0. Logout\n";
    std::cout << "=================================\n";
    std::cout << "Choose an option: ";
}

void show_admin_menu()
{
    std::cout << "\n=================================\n";
    std::cout << "       INTERACTIVE DEV-BANK        \n";
    std::cout << "=================================\n";
    std::cout << "1. Consult account data\n";
    std::cout << "2. Transfer Money\n";
    std::cout << "3. Block/Unblock Account\n";
    std::cout << "4. Set Credit Limit\n";
    std::cout << "5. View Transaction History\n";
    std::cout << "0. Logout\n";
    std::cout << "=================================\n";
    std::cout << "Choose an option: ";
}

void show_create_account_menu()
{
    std::string owner_name = "";
    std::string username = "";
    std::string password = "";

    std::cout << "\n--- Create New Account ---\n";

    std::cin.ignore(10000, '\n');

    std::cout << "Enter your name: ";
    std::getline(std::cin, owner_name);

    std::cout << "Enter a username: ";
    std::getline(std::cin, username);

    std::cout << "Enter a password: ";
    std::getline(std::cin, password);

    if (!bank_service.create_account(0.0, 100.0, owner_name, username, password))
    {
        std::cout << "Failed to create account. Please check if the ID already exists or if the data is valid.\n";
        return;
    }
    bank_service.save_to_file("accounts.json");
    bank_service.save_transactions_log("transactions.txt");
    std::cout << "Account created successfully!\n";
}

void show_consult_account_menu()
{
    int account_id = 0;

    std::cout << "\n--- Consult Account Data ---\n";

    account_id = session_manager.get_logged_id();

    if (session_manager.is_admin())
    {
        std::cout << "Enter the account ID: ";

        if (!(std::cin >> account_id))
        {
            std::cout << "Invalid input! Please enter an integer.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return;
        }
    }

    auto account = bank_service.get_account(account_id);

    std::cin.ignore(10000, '\n');

    if (!account)
    {
        std::cout << "Account not found!\n";
        return;
    }

    std::cout << "--- Account Data ---\n";
    std::cout << "Owner: " << account->get_owner_name() << "\n";
    std::cout << "Balance: $" << account->get_balance() << "\n";
    std::cout << "Credit Limit: $" << account->get_credit_limit() << "\n";
    std::cout << "Blocked: " << (account->is_blocked() ? "Yes" : "No") << "\n";
    std::cout << "Username: " << account->get_username() << "\n";
}

void show_transfer_menu()
{
    int from_account_id = session_manager.get_logged_id();
    int to_account_id = 0;
    double amount = 0.0;

    std::cout << "\n--- Perform Transfer ---\n";

    if (session_manager.is_admin())
    {
        std::cout << "Enter the origin account ID: ";

        if (!(std::cin >> from_account_id))
        {
            std::cout << "Invalid input! Please enter an integer.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return;
        }
    }

    std::cout << "Enter the destination account ID: ";

    if (!(std::cin >> to_account_id))
    {
        std::cout << "Invalid input! Please enter an integer.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }

    std::cout << "Enter the transfer amount: ";

    if (!(std::cin >> amount))
    {
        std::cout << "Invalid input! Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }

    std::cin.ignore(10000, '\n');

    if (!bank_service.transfer(from_account_id, to_account_id, amount))
    {
        std::cout << "Transfer failed! Please check the account IDs and available funds.\n";
        return;
    }

    std::cout << "Transfer successful!\n";
    bank_service.save_to_file("accounts.json");
    bank_service.save_transactions_log("transactions.txt");
}

void show_login_menu()
{
    std::string username = "";
    std::string password = "";

    std::cout << "\n--- Log In ---\n";

    std::cin.ignore(10000, '\n');

    std::cout << "Enter your username: ";
    std::getline(std::cin, username);

    std::cout << "Enter your password: ";
    std::getline(std::cin, password);

    int account_id = bank_service.login(username, password);

    if (account_id == -1)
    {
        std::cout << "Login failed! Please check your username and password.\n";
        return;
    }

    auto account = bank_service.get_account(account_id);
    if (!account)
    {
        std::cout << "Account not found after login! This should not happen.\n";
        return;
    }

    std::cout << "Login successful! Welcome, " << account->get_owner_name() << ".\n";
    session_manager.login(account_id, account->get_user_role(), account->get_owner_name());
    return;
}

void show_block_unblock_account_menu()
{
    int account_id = 0;

    std::cout << "\n--- Block/Unblock Account ---\n";
    std::cout << "Enter the account ID: ";

    if (!(std::cin >> account_id))
    {
        std::cout << "Invalid input! Please enter an integer.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }

    auto account = bank_service.get_account(account_id);

    if (!account)
    {
        std::cout << "Account not found!\n";
        return;
    }

    if (account->is_blocked())
    {
        if (!bank_service.unblock_account(account_id))
        {
            std::cout << "Failed to unblock the account. It might already be unblocked.\n";
            return;
        }

        std::cout << "Account unblocked successfully!\n";
    }
    else
    {
        if (!bank_service.block_account(account_id))
        {
            std::cout << "Failed to block the account. It might already be blocked.\n";
            return;
        }

        std::cout << "Account blocked successfully!\n";
    }

    bank_service.save_to_file("accounts.json");
    bank_service.save_transactions_log("transactions.txt");
}

void show_set_credit_limit_menu()
{
    int account_id = 0;
    double new_credit_limit = 0.0;

    std::cout << "\n--- Set Credit Limit ---\n";
    std::cout << "Enter the account ID: ";

    if (!(std::cin >> account_id))
    {
        std::cout << "Invalid input! Please enter an integer.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }

    auto account = bank_service.get_account(account_id);

    if (!account.has_value())
    {
        std::cout << "Account not found!\n";
        return;
    }

    std::cout << "Enter the new credit limit: ";

    if (!(std::cin >> new_credit_limit))
    {
        std::cout << "Invalid input! Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }

    if (!bank_service.set_credit_limit(account_id, new_credit_limit))
    {
        std::cout << "Failed to set the new credit limit. Please ensure it's a non-negative value.\n";
        return;
    }

    bank_service.save_to_file("accounts.json");
    bank_service.save_transactions_log("transactions.txt");
    std::cout << "Credit limit updated successfully!\n";
}

void show_transaction_history_menu()
{
    int account_id = session_manager.get_logged_id();

    std::cout << "\n--- Transaction History ---\n";

    if (session_manager.is_admin())
    {
        std::cout << "Enter the account ID: ";

        if (!(std::cin >> account_id))
        {
            std::cout << "Invalid input! Please enter an integer.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return;
        }
    }

    std::cin.ignore(10000, '\n');

    auto transactions = bank_service.get_account_transactions(account_id);

    if (transactions.empty())
    {
        std::cout << "No transactions found for this account.\n";
        return;
    }

    std::cout << "\n"
              << std::string(90, '=') << "\n";
    std::cout << std::left << std::setw(12) << "From ID" << std::setw(12) << "To ID"
              << std::setw(15) << "Amount" << std::setw(35) << "Timestamp" << std::setw(16) << "Status\n";
    std::cout << std::string(90, '-') << "\n";

    for (const auto &trans : transactions)
    {
        auto time_t = std::chrono::system_clock::to_time_t(trans.timestamp);
        auto tm = *std::localtime(&time_t);
        char time_str[30];
        std::strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", &tm);

        std::cout << std::left << std::setw(12) << trans.from_account_id
                  << std::setw(12) << trans.to_account_id
                  << std::setw(15) << std::fixed << std::setprecision(2) << "$" << trans.amount
                  << std::setw(35) << time_str
                  << std::setw(16) << (trans.success ? "SUCCESS" : "FAILED") << "\n";
    }
    std::cout << std::string(90, '=') << "\n";
}

int main()
{
    int option = -1;
    bank_service.load_from_file("accounts.json");
    bank_service.load_transactions_log("transactions.txt");

    while (true)
    {
        if (session_manager.is_logged_in() && session_manager.is_client())
        {
            show_client_menu();
        }
        else if (session_manager.is_admin())
        {
            show_admin_menu();
        }
        else
        {
            show_guest_menu();
        }

        if (!(std::cin >> option))
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input! Please enter an integer.\n";
            continue;
        }

        if (session_manager.get_logged_id() == -1)
        {
            switch (option)
            {
            case 1:
                show_login_menu();
                break;
            case 2:
                show_create_account_menu();
                break;
            case 0:
                std::cout << "Exiting the system. Goodbye!\n";
                bank_service.save_transactions_log("transactions.txt");
                return 0;
            default:
                std::cout << "Invalid option! Please try again.\n";
                break;
            }
        }
        else if (session_manager.is_logged_in() && session_manager.is_client())
        {
            switch (option)
            {
            case 1:
                show_consult_account_menu();
                break;
            case 2:
                show_transfer_menu();
                break;
            case 3:
                show_transaction_history_menu();
                break;
            case 0:
                std::cout << "Logging out...\n";
                session_manager.logout();
                break;
            default:
                std::cout << "Invalid option! Please try again.\n";
                break;
            }
        }
        else if (session_manager.is_logged_in() && session_manager.is_admin())
        {
            switch (option)
            {
            case 1:
                show_consult_account_menu();
                break;
            case 2:
                show_transfer_menu();
                break;
            case 3:
                show_block_unblock_account_menu();
                break;
            case 4:
                show_set_credit_limit_menu();
                break;
            case 5:
                show_transaction_history_menu();
                break;
            case 0:
                std::cout << "Logging out...\n";
                session_manager.logout();
                break;
            default:
                std::cout << "Invalid option! Please try again.\n";
                break;
            }
        }
    }
    bank_service.save_transactions_log("transactions.txt");
    return 0;
}