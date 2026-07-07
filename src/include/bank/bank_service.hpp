#pragma once

#include <map>
#include <optional>
#include <vector>
#include <chrono>
#include "bank/account.hpp"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace bank
{
    struct Transaction
    {
        int from_account_id;
        int to_account_id;
        double amount;
        std::chrono::system_clock::time_point timestamp;
        bool success;
        std::string reason; // "success" or error description
    };
}

#ifdef SYSTEM_DEBUG_MODE
#define LOG_DEBUG(x) std::cout << "\n[DEBUG] " << x << std::endl
#else
#define LOG_DEBUG(x)
#endif

namespace bank
{
    class BankService
    {
    public:
        bool save_to_file(const std::string &filename);
        bool load_from_file(const std::string &filename);

        bool create_account(double initial_balance, double credit_limit, const std::string &owner_name, const std::string &username, const std::string &password);
        int login(const std::string &username, const std::string &password);
        bool transfer(int from_account_id, int to_account_id, double amount);
        bool block_account(int account_id);
        bool unblock_account(int account_id);
        bool set_credit_limit(int account_id, double new_credit_limit);
        [[nodiscard]] std::optional<Account> get_account_by_username(const std::string &username) const;
        // [[nodiscard]] const std::map<int, Account> &get_accounts() const;
        [[nodiscard]] std::optional<Account> get_account(int account_id) const;

        // Transaction logging methods
        [[nodiscard]] const std::vector<Transaction> &get_transaction_history() const;
        [[nodiscard]] std::vector<Transaction> get_account_transactions(int account_id) const;
        bool save_transactions_log(const std::string &filename);
        bool load_transactions_log(const std::string &filename);

    private:
        int next_account_id = 0;
        std::map<int, Account> m_accounts;
        std::vector<Transaction> m_transaction_log;

        std::optional<Account> get_account_internal(int account_id) const;
        void log_transaction(int from_id, int to_id, double amount, bool success, const std::string &reason);
    };
}