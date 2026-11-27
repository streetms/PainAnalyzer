//
// Created by konstantin on 15.04.2026.
//

#pragma once

#include <cpppg/ConnectionPool.h>
#include <cpppg/Database.h>
#include <cpppg/Connection.h>
#include "infrastructure/database/repositories/IdentityRepository.h"
#include "infrastructure/database/repositories/TokenRepository.h"
#include "modules/auth/AuthHandlers.h"
#include "modules/pain/PainEpisodeHandlers.h"
#include "modules/pain/PainEpisodeRepository.h"
struct AppContext {
    AppContext( net::io_context& ioc,size_t connectionPoolSize, size_t threadPoolSize) :
    ioc_(ioc),
    connectionPool_("", connectionPoolSize, &AppContext::prepareStatements),
    db_(connectionPool_,threadPoolSize),
    authService_(db_, ioc.get_executor()),
    painEpisodeService_(db_),
    authHandler(authService_),
    painEpisodeHandler(painEpisodeService_){}
private:
    static void prepareStatements(db::Connection& connection) {
        IdentityRepository::prepare(connection);
        TokenRepository::prepare(connection);
        PainEpisodeRepository::prepare(connection);
    }

    net::io_context& ioc_;
    db::ConnectionPool connectionPool_;
    db::Database db_;

public:
    AuthService authService_;
    PainEpisodeService painEpisodeService_;
    AuthHandler authHandler;
    PainEpisodeHandlers painEpisodeHandler;
};
