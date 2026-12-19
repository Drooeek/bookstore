#pragma once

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
};
