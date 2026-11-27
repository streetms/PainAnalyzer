#pragma once
#include "utils/alias.h"
#include "AuthService.h"

class AuthHandler {
public:
    db::Task<Response> registerUser(Request req);
    db::Task<Response> verifyMagicLink(Request req);
    AuthHandler(AuthService& authService);
private:
    AuthService& auth_;
};

