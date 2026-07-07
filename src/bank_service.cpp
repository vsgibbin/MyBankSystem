#include <fstream>
#include <filesystem>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cctype>
#include "bank/bank_service.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;

std::string to_lowercase(const std::string &str)
{
    std::string lower_str = str;
    std::transform(lower_str.begin(), lower_str.end(), lower_str.begin(),
                   [](unsigned char c)
                   { return std::tolower(c); });
    return lower_str;
}

namespace bank
{
    bool BankService::save_to_file(const std::string &filename)
    {
        try
        {
            json j_root;
            json j_accounts_array = json::array();
            int max_id = 0;
            fs::path data_folder = fs::path(PROJECT_ROOT_DIR) / "data";
            fs::path full_path = data_folder / filename;

            fs::create_directories(data_folder);

            LOG_DEBUG("Saving accounts to file: " << full_path.string());

            for (const auto &pair : m_accounts)
            {
                int account_id = pair.first;
                const Account &account = pair.second;

                if (account_id > max_id)
                {
                    max_id = account_id;
                }

                j_accounts_array.push_back({{"account_id", account_id},
                                            {"balance", account.get_balance()},
                                            {"credit_limit", account.get_credit_limit()},
                                            {"owner_name", account.get_owner_name()},
                                            {"blocked", account.is_blocked()},
                                            {"username", account.get_username()},
                                            {"password", account.get_password()},
                                            {"user_role", account.get_user_role()}});
            }

            j_root["accounts"] = j_accounts_array;
            j_root["next_account_id"] = max_id + 1;

            std::ofstream file(full_path.string());
            if (!file.is_open())
            {
                return false;
            }

            file << j_root.dump(4);
            file.close();

            LOG_DEBUG("Accounts saved to file: " << full_path.string());
            return true;
        }
        catch (const std::exception &e)
        {
            LOG_DEBUG("Error saving accounts to file: " << e.what());
            std::cerr << "Error saving accounts to file: " << e.what() << std::endl;
            return false;
        }
    }

    bool BankService::load_from_file(const std::string &filename)
    {
        try
        {
            fs::path data_folder = fs::path(PROJECT_ROOT_DIR) / "data";
            fs::path full_path = data_folder / filename;

            fs::create_directories(data_folder);
            std::ifstream file(full_path.string());
            if (!file.is_open())
            {
                return false;
            }

            json j_accounts;
            file >> j_accounts;
            file.close();

            m_accounts.clear();

            LOG_DEBUG("Loading accounts from file: " << full_path.string());

            for (const auto &j_account : j_accounts["accounts"])
            {
                int account_id = j_account["account_id"];
                double balance = j_account["balance"];
                double credit_limit = j_account["credit_limit"];
                std::string owner_name = j_account["owner_name"];
                std::string username = j_account["username"];
                std::string password = j_account["password"];
                bool blocked = j_account["blocked"];
                UserRole user_role = j_account["user_role"];

                m_accounts.emplace(account_id, Account(balance, credit_limit, owner_name, username, password, blocked, user_role));
            }

            next_account_id = j_accounts["next_account_id"];

            LOG_DEBUG("Accounts loaded from file: " << full_path.string());
            LOG_DEBUG("Next account ID: " << next_account_id);

            return true;
        }
        catch (const std::exception &e)
        {
            LOG_DEBUG("Error loading accounts from file: " << e.what());
            std::cerr << "Error loading accounts from file: " << e.what() << std::endl;
            return false;
        }
    }

    bool BankService::create_account(double initial_balance, double credit_limit, const std::string &owner_name, const std::string &username, const std::string &password)
    {
        int account_id = next_account_id == 0 ? 1 : next_account_id;

        LOG_DEBUG("Creating account with ID: " << account_id);

        if (m_accounts.find(account_id) != m_accounts.end())
        {
            return false;
        }

        if (initial_balance < 0.0 || credit_limit < 0.0 || owner_name.empty())
        {
            return false;
        }

        if (get_account_by_username(username).has_value())
        {
            return false;
        }

        m_accounts.emplace(account_id, Account(initial_balance, credit_limit, owner_name, username, password));

        next_account_id = account_id + 1;
        return true;
    }

    int BankService::login(const std::string &username, const std::string &password)
    {
        std::string username_lower = to_lowercase(username);
        for (const auto &pair : m_accounts)
        {
            const Account &account = pair.second;
            std::string account_username = to_lowercase(account.get_username());
            if (account_username == username_lower && account.get_password() == password)
            {
                return pair.first;
            }
        }
        return -1;
    }

    bool BankService::transfer(int from_account_id, int to_account_id, double amount)
    {
        if (from_account_id == to_account_id)
        {
            log_transaction(from_account_id, to_account_id, amount, false, "Self-transfer not allowed");
            return false;
        }

        auto from_account = m_accounts.find(from_account_id);
        auto to_account = m_accounts.find(to_account_id);

        if (from_account == m_accounts.end() || to_account == m_accounts.end())
        {
            log_transaction(from_account_id, to_account_id, amount, false, "Account not found");
            return false;
        }

        if (from_account->second.is_blocked() || to_account->second.is_blocked())
        {
            log_transaction(from_account_id, to_account_id, amount, false, "Account blocked");
            return false;
        }

        if (!from_account->second.withdraw(amount))
        {
            log_transaction(from_account_id, to_account_id, amount, false, "Insufficient funds");
            return false;
        }

        if (!to_account->second.deposit(amount))
        {
            from_account->second.deposit(amount);
            log_transaction(from_account_id, to_account_id, amount, false, "Deposit failed");
            return false;
        }

        log_transaction(from_account_id, to_account_id, amount, true, "success");
        return true;
    }

    bool BankService::block_account(int account_id)
    {
        auto account = m_accounts.find(account_id);
        if (account != m_accounts.end())
        {
            account->second.block_account();
            return true;
        }
        return false;
    }

    bool BankService::unblock_account(int account_id)
    {
        auto account = m_accounts.find(account_id);
        if (account != m_accounts.end())
        {
            account->second.unblock_account();
            return true;
        }
        return false;
    }

    bool BankService::set_credit_limit(int account_id, double new_credit_limit)
    {
        auto account = m_accounts.find(account_id);
        if (account != m_accounts.end())
        {
            account->second.set_credit_limit(new_credit_limit);
            return true;
        }
        return false;
    }

    [[nodiscard]] std::optional<Account> BankService::get_account_by_username(const std::string &username) const
    {
        std::string username_lower = to_lowercase(username);
        for (const auto &pair : m_accounts)
        {
            const Account &account = pair.second;
            std::string account_username = to_lowercase(account.get_username());
            if (account_username == username_lower)
            {
                return account;
            }
        }
        return std::nullopt;
    }

    [[nodiscard]] std::optional<Account> BankService::get_account_internal(int account_id) const
    {
        auto it = m_accounts.find(account_id);
        if (it != m_accounts.end())
        {
            return it->second;
        }
        return std::nullopt;
    }

    // [[nodiscard]] const std::map<int, Account> &BankService::get_accounts() const
    // {
    //     return m_accounts;
    // }

    [[nodiscard]] std::optional<Account> BankService::get_account(int account_id) const
    {
        auto it = m_accounts.find(account_id);
        if (it != m_accounts.end())
        {
            return it->second;
        }
        return std::nullopt;
    }

    void BankService::log_transaction(int from_id, int to_id, double amount, bool success, const std::string &reason)
    {
        Transaction transaction{
            from_id,
            to_id,
            amount,
            std::chrono::system_clock::now(),
            success,
            reason};
        m_transaction_log.push_back(transaction);
    }

    [[nodiscard]] const std::vector<Transaction> &BankService::get_transaction_history() const
    {
        return m_transaction_log;
    }

    [[nodiscard]] std::vector<Transaction> BankService::get_account_transactions(int account_id) const
    {
        std::vector<Transaction> account_transactions;
        for (const auto &transaction : m_transaction_log)
        {
            if (transaction.from_account_id == account_id || transaction.to_account_id == account_id)
            {
                account_transactions.push_back(transaction);
            }
        }
        return account_transactions;
    }

    bool BankService::save_transactions_log(const std::string &filename)
    {
        fs::path data_folder = fs::path(PROJECT_ROOT_DIR) / "data";
        fs::path full_path = data_folder / filename;

        fs::create_directories(data_folder);

        std::ofstream file(full_path.string());
        if (!file.is_open())
        {
            return false;
        }

        // Write header
        file << "FROM_ID|TO_ID|AMOUNT|TIMESTAMP|SUCCESS|REASON\n";

        // Write transactions
        for (const auto &transaction : m_transaction_log)
        {
            auto time = std::chrono::system_clock::to_time_t(transaction.timestamp);
            std::stringstream ss;
            ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");

            file << transaction.from_account_id << "|"
                 << transaction.to_account_id << "|"
                 << std::fixed << std::setprecision(2) << transaction.amount << "|"
                 << ss.str() << "|"
                 << (transaction.success ? "true" : "false") << "|"
                 << transaction.reason << "\n";
        }

        file.close();
        LOG_DEBUG("Transactions saved to file: " << full_path.string());
        return true;
    }

    bool BankService::load_transactions_log(const std::string &filename)
    {
        fs::path data_folder = fs::path(PROJECT_ROOT_DIR) / "data";
        fs::path full_path = data_folder / filename;

        if (!fs::exists(full_path))
        {
            LOG_DEBUG("Transaction log file not found: " << full_path.string());
            return true; // File doesn't exist yet, that's okay
        }

        std::ifstream file(full_path.string());
        if (!file.is_open())
        {
            return false;
        }

        std::string line;
        bool is_header = true;

        while (std::getline(file, line))
        {
            if (is_header)
            {
                is_header = false;
                continue; // Skip header line
            }

            if (line.empty())
                continue;

            // Parse CSV line: FROM_ID|TO_ID|AMOUNT|TIMESTAMP|SUCCESS|REASON
            std::stringstream ss(line);
            std::string token;
            std::vector<std::string> fields;

            while (std::getline(ss, token, '|'))
            {
                fields.push_back(token);
            }

            if (fields.size() < 6)
                continue; // Skip malformed lines

            try
            {
                int from_id = std::stoi(fields[0]);
                int to_id = std::stoi(fields[1]);
                double amount = std::stod(fields[2]);
                bool success = fields[4] == "true";
                std::string reason = fields[5];

                // Parse timestamp: "2026-07-07 14:30:45"
                std::tm tm = {};
                std::stringstream time_ss(fields[3]);
                time_ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");

                auto timestamp = std::chrono::system_clock::from_time_t(std::mktime(&tm));

                Transaction transaction{from_id, to_id, amount, timestamp, success, reason};
                m_transaction_log.push_back(transaction);
            }
            catch (const std::exception &e)
            {
                LOG_DEBUG("Error parsing transaction line: " << line);
                continue;
            }
        }

        file.close();
        LOG_DEBUG("Transactions loaded from file: " << full_path.string());
        return true;
    }
} // namespace bank