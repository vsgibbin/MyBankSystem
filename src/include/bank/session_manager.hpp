#pragma once

#include "account.hpp"

namespace bank
{

    class SessionManager
    {
    private:
        int m_logged_id = -1;
        UserRole m_logged_role = UserRole::Client;
        std::string m_logged_name = "";

    public:
        static SessionManager &get_instance()
        {
            static SessionManager instance;
            return instance;
        }

        void login(int id, UserRole role, const std::string &name)
        {
            m_logged_id = id;
            m_logged_role = role;
            m_logged_name = name;
        }

        void logout()
        {
            m_logged_id = -1;
            m_logged_role = UserRole::Client;
            m_logged_name = "";
        }

        bool is_logged_in() const { return m_logged_id != -1; }
        int get_logged_id() const { return m_logged_id; }
        [[nodiscard]] UserRole get_logged_role() const { return m_logged_role; }
        [[nodiscard]] std::string get_logged_name() const { return m_logged_name; }
        [[nodiscard]] bool is_admin() const { return m_logged_role == UserRole::Admin; }
        [[nodiscard]] bool is_client() const { return m_logged_role == UserRole::Client; }
    };

} // namespace bank
