#include "../../include/manager/UsersManager.hpp"
#include <vector>

UsersManager::UsersManager() 
    : users_dat_("users.dat"),
      users_idx_("users.idx")
{
    initalise();
}
UsersManager::~UsersManager() = default;

void UsersManager::initalise() {
    if (findIndex("root") != NULL_ACCOUNT) return;

    Account root{};
    std::strcpy(root.userid, "root");
    std::strcpy(root.username, "root");
    std::strcpy(root.password, "sjtu");
    root.privilege = 7;
    addUser(root);
}

long long UsersManager::findIndex(const char* userid) {
    std::vector<long long> index;
    UserID key(userid);
    users_idx_.find(key, index);
    if (index.empty()) return NULL_ACCOUNT;
    else return index[0];
}

void UsersManager::addUser(const Account &account) {
    
}
void UsersManager::updateUser(const Account &account) {

}
void UsersManager::findByUserID(const char *userid, Account &out) {

}
void UsersManager::removeUser(const char *userid) {

}