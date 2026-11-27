#pragma once

#include <boost/asio.hpp>
#include <string>
#include "infrastructure/database/repositories/IdentityRepository.h"
#include "infrastructure/database/repositories/TokenRepository.h"
#include "cpppg/Database.h"
namespace net = boost::asio;

class AuthService
{
    db::Database& db_;
    net::any_io_executor executor_;
public:
    AuthService(db::Database& db, net::any_io_executor executor)
        : db_(db), executor_(std::move(executor)) {}

    std::string getTokenFromTarget(const std::string& target);
    db::Task<void> insertMagicLinkToken(db::Bytes token_hash, std::string_view identity_type,std::string_view identifier);
    db::Task<void> sendAuthLinkToEmail(std::string_view email,std::string_view token);
    net::awaitable<void> createUser(std::string_view hash, std::string_view type_id, std::string_view id);
private:
    net::awaitable<void> sendAuthLinkToEmailImpl(std::string email, std::string token);
    std::string to_html_link(std::string_view text, std::string_view link);
    IdentityRepository identityRepository_;
    TokenRepository tokenRepository_;
};
