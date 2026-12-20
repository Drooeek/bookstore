#pragma once

#include <vector>
#include<cstring>

struct Account {
    char userid[31]    = {};
    char username[31]  = {};
    char password[31]  = {};
    int privilege      = 0;
};

struct Book {
    char isbn[21]     = {};
    char name[61]     = {};
    char author[61]   = {};
    char keyword[61]  = {};
    long long price   = 0;
    long long stock   = 0;
};

struct FinanceRecord {
    bool is_income     = false;
    long long amount   = 0;
    char isbn[21]      = {};
    long long quantity = 0;
};

enum class OperationType : int {
    REGISTER,
    SU,
    LOGOUT,
    PASSWD,
    USERADD,
    DELETE,
    SELECT,
    MODIFY,
    IMPORT,
    BUY,
    SHOW,
};

struct OperationRecord {
    OperationType operation_type = OperationType::REGISTER;
    char userid[31]              = {};
    bool is_work                 = false;
    char detail[256]             = {};
};

struct LoginFrame {
    char userid[31]        = {};
    int privilege          = 0;
    char selected_isbn[21] = {};
    bool has_selected      = false;
};

class LoginStack {
private:
    std::vector<LoginFrame> login_stack_;
public:
    void push(const LoginFrame& frame) {
        login_stack_.push_back(frame);
    }

    void pop() {
        login_stack_.pop_back();
    }

    const LoginFrame& top() const {
        return login_stack_.back();
    }

    bool empty() const {
        return login_stack_.empty();
    }

    bool isLoggedIn(const char* userid) const {
        for (const LoginFrame& loginer : login_stack_) {
            if (strcmp(loginer.userid, userid) == 0)
                return true;
        }
        return false;
    }
};
