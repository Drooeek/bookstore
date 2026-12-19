#include "../../include/manager/UsersManager.hpp"
#include "../../include/utils/Error.hpp"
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

void UsersManager::findByUserID(const char *userid, Account &out) {
    long long index = findIndex(userid);
    if (index == NULL_ACCOUNT) {
        throw Error("user not found");
    }
    users_dat_.get(index, out);
}

void UsersManager::addUser(const Account &account) {
    if (findIndex(account.userid) != NULL_ACCOUNT) {
        throw Error("user exists");
    }
    long long index = users_dat_.append(account);
    UserID userid(account.userid);
    users_idx_.insert(userid, index);
}
void UsersManager::updateUser(const Account &account) {
    long long index = findIndex(account.userid);
    if (index == NULL_ACCOUNT) {
        throw Error("user not found");
    }
    users_dat_.update(index, account);
}
void UsersManager::removeUser(const char *userid) {

}