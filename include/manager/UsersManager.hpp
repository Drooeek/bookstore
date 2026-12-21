#pragma once

#include "../utils/RecordArray.hpp"
#include "../utils/UnrolledMap.hpp"
#include "../Model.hpp"
#include "../Key.hpp"

class UsersManager {
private:
    static constexpr long long NULL_ACCOUNT = -1;

    RecordArray<Account> users_dat_;
    UnrolledMap<UserID, long long> users_idx_;

    void initalise();                                 // 创建 root 账户
    long long findIndex(const char* userid) const ;   // 不存在返回 NULL_ACCOUNT
    
public:
    UsersManager();
    ~UsersManager();

    bool findByUserID(const char *userid, Account &out) const;

    bool addUser(const Account &account);
    bool updateUser(const Account &account);
    bool removeUser(const char *userid);

    void clear();
};