#include "bank/account.hpp"

namespace bank
{
    Account::Account(double initial_balance, double credit_limit, std::string owner_name, std::string username, std::string password, bool is_blocked, UserRole user_role)
        : m_balance(initial_balance),
          m_credit_limit(credit_limit),
          m_owner_name(std::move(owner_name)),
          m_username(std::move(username)),
          m_password(std::move(password)),
          m_is_blocked(is_blocked),
          m_user_role(user_role)
    {
        if (m_balance < 0.0)
        {
            m_balance = 0.0;
        }

        if (m_credit_limit < 0.0)
        {
            m_credit_limit = 0.0;
        }
    }

    bool Account::deposit(double amount)
    {
        if (m_is_blocked || amount <= 0.0)
            return false;

        m_balance += amount;

        return true;
    }

    bool Account::withdraw(double amount)
    {
        if (m_is_blocked || amount <= 0.0)
            return false;

        if ((m_balance + m_credit_limit) < amount)
            return false;

        m_balance -= amount;

        return true;
    }

    [[nodiscard]] double Account::get_balance() const
    {
        return m_balance;
    }

    [[nodiscard]] double Account::get_credit_limit() const
    {
        return m_credit_limit;
    }

    [[nodiscard]] std::string Account::get_owner_name() const
    {
        return m_owner_name;
    }

    [[nodiscard]] bool Account::is_blocked() const
    {
        return m_is_blocked;
    }

    [[nodiscard]] UserRole Account::get_user_role() const
    {
        return m_user_role;
    }

    [[nodiscard]] std::string Account::get_username() const
    {
        return m_username;
    }

    [[nodiscard]] std::string Account::get_password() const
    {
        return m_password;
    }

    bool Account::set_credit_limit(double new_limit)
    {
        if (new_limit < 0.0)
            return false;

        m_credit_limit = new_limit;
        return true;
    }

    bool Account::block_account()
    {
        if (m_is_blocked)
            return false;

        m_is_blocked = true;

        return true;
    }

    bool Account::unblock_account()
    {
        if (!m_is_blocked)
            return false;

        m_is_blocked = false;

        return true;
    }

}