#include "../../include/manager/UsersManager.hpp"
#include "../../include/utils/DataPath.hpp"
#include <vector>

UsersManager::UsersManager() 
    : users_dat_(dataPath("users.dat")),
      users_idx_(dataPath("users.idx"))
{
    initalise();
}
UsersManager::~UsersManager() = default;

void UsersManager::clear() {
    users_dat_.clear();
    users_idx_.clear();
    initalise();
}

void UsersManager::initalise() {
    if (findIndex("root") != NULL_ACCOUNT) return;

    Account root{};
    strcpy(root.userid, "root");
    strcpy(root.username, "root");
    strcpy(root.password, "sjtu");
    root.privilege = 7;
    addUser(root);
}

long long UsersManager::findIndex(const char* userid) const {
    std::vector<long long> index;
    UserID key(userid);
    users_idx_.find(key, index);
    if (index.empty()) return NULL_ACCOUNT;
    else return index[0];
}

bool UsersManager::findByUserID(const char *userid, Account &out) const {
    long long index = findIndex(userid);
    if (index == NULL_ACCOUNT) {
        return false;
    }
    users_dat_.get(index, out);
    return true;
}

bool UsersManager::addUser(const Account &account) {
    if (findIndex(account.userid) != NULL_ACCOUNT) {
        return false;
    }
    long long index = users_dat_.append(account);
    UserID key(account.userid);
    users_idx_.insert(key, index);
    return true;
}

bool UsersManager::updateUser(const Account &account) {
    long long index = findIndex(account.userid);
    if (index == NULL_ACCOUNT) {
        return false;
    }
    users_dat_.update(index, account);
    return true;
}

bool UsersManager::removeUser(const char *userid) {
    long long index = findIndex(userid);
    if (index == NULL_ACCOUNT) {
        return false;
    }
    users_dat_.erase(index);
    UserID key(userid);
    users_idx_.erase(key, index);
    return true;
}