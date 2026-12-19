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

    void findByUserID(const char *userid, Account &out) const;

    void addUser(const Account &account);
    void updateUser(const Account &account);
    void removeUser(const char *userid);
};