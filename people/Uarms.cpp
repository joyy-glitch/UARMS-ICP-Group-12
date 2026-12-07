#include "common/Login.h"
#include "common/DBConnection.h"
#include "people/PeopleMenu.h"

int main() {
    User user;
    if (!loginScreen(user)) return 0;
    peopleMenu(user);
    DBConnection::close();
    return 0;
}