#pragma once

#include <string>

namespace bank
{
    enum class UserRole
    {
        Client,
        Admin
    };

    class Account
    {
    private:
        double m_balance;
        double m_credit_limit;
        std::string m_owner_name;
        std::string m_username;
        std::string m_password;
        bool m_is_blocked;
        UserRole m_user_role;

    public:
        explicit Account(double initial_balance, double credit_limit, std::string owner_name, std::string username, std::string password, bool is_blocked = false, UserRole user_role = UserRole::Client);

        bool deposit(double amount);
        bool withdraw(double amount);
        [[nodiscard]] double get_balance() const;
        [[nodiscard]] double get_credit_limit() const;
        [[nodiscard]] std::string get_owner_name() const;
        [[nodiscard]] bool is_blocked() const;
        [[nodiscard]] UserRole get_user_role() const;
        [[nodiscard]] std::string get_username() const;
        [[nodiscard]] std::string get_password() const; // TODO: Returning std::string temporarily for testing/educational purposes. In a real application, consider using a secure method to handle passwords.

        bool set_credit_limit(double new_limit);
        bool block_account();
        bool unblock_account();
    };
} // namespace bank