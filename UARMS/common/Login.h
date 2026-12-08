#pragma once
#include "common/User.h"

bool login(User& user);

// Shows the login screen and allows 3 tries. Returns true and fills user when login works.
bool loginScreen(User& user);
