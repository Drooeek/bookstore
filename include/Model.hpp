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
    char isbn[21]      = {};
    char bookname[241] = {};
    char author[241]   = {};
    char keyword[241]  = {};
    long long price    = 0;
    long long stock    = 0;
};

struct FinanceRecord {
    bool is_income     = false;
    long long amount   = 0;
    char isbn[21]      = {};
    long long quantity = 0;
};

struct OperationRecord {
    char operation[11] = {};
    char userid[31]    = {};
    bool is_work       = false;
    char detail[1024]   = {};
};

struct LoginFrame {
    char userid[31]        = {".visitor"};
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

    void renameSelected(const char* old_isbn, const char* new_isbn) {
        for (LoginFrame& loginer : login_stack_) {
            if (loginer.has_selected && strcmp(loginer.selected_isbn, old_isbn) == 0) {
                strcpy(loginer.selected_isbn, new_isbn);
            }
        }
    }
};
