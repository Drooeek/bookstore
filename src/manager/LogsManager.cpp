#include "../../include/manager/LogsManager.hpp"
#include "../../include/utils/Utils.hpp"
#include "../../include/utils/DataPath.hpp"
#include "Key.hpp"
#include <iostream>
 
LogsManager::LogsManager()
    : finance_dat_(dataPath("finance.dat")),
      operation_dat_(dataPath("operation.dat")),
      operation_idx_(dataPath("operation.idx")) {}
LogsManager::~LogsManager() = default;

void LogsManager::clear() {
    finance_dat_.clear();
    operation_dat_.clear();
    operation_idx_.clear();
}

void LogsManager::printFinance(const FinanceRecord& record) const {
    if (record.is_income) {
        std::cout << "earn $" << Utils::amountToString(record.amount)
                  << " by selling " << record.quantity
                  << " books with ISBN: " << record.isbn << '\n';
    } else {
        std::cout << "cost $" << Utils::amountToString(record.amount)
                  << " by importing " << record.quantity
                  << " books with ISBN: " << record.isbn << '\n';    
    }
}

void LogsManager::printOperation(const OperationRecord& record) const {
    std::cout << record.userid << ": "
              << record.operation << ' '
              << record.detail << '\n';
}
    
void LogsManager::appendFinance(const FinanceRecord &record) {
    finance_dat_.append(record);
}

void LogsManager::appendOperation(const OperationRecord &record) {
    long long index = operation_dat_.append(record);
    if (record.is_work) {
        UserID key(record.userid);
        operation_idx_.insert(key, index);
    }
}

bool LogsManager::showLastFinance(long long count) const {
    if (count < 0) {
        return false;
    }
    if (count == 0) {
        std::cout << '\n';
        return true;
    }
    long long total_count = finance_dat_.size();
    if (count > total_count) {
        return false;
    }
    long long income = 0;
    long long outcome = 0;
    for (long long index = total_count - count; index < total_count; ++index) {
        FinanceRecord record{};
        finance_dat_.get(index, record);
        if (record.is_income) income += record.amount;
        else outcome += record.amount;
    }
    std::cout << "+ " << Utils::amountToString(income)
              << " - " << Utils::amountToString(outcome) << '\n';
    return true;
}

void LogsManager::showAllFinance() const {
    long long total_count = finance_dat_.size();
    long long income = 0;
    long long outcome = 0;
    for (long long index = 0; index < total_count; ++index) {
        FinanceRecord record{};
        finance_dat_.get(index, record);
        if (record.is_income) income += record.amount;
        else outcome += record.amount;
    }
    std::cout << "+ " << Utils::amountToString(income)
              << " - " << Utils::amountToString(outcome) << '\n';
}

void LogsManager::reportOperation() const {
    long long total_count = operation_dat_.size();
    if (total_count == 0) {
        std::cout << "nothing happened\n";
        return;
    }
    for (long long index = 0; index < total_count; ++index) {
        OperationRecord record{};
        operation_dat_.get(index, record);
        printOperation(record);
    }
}

void LogsManager::reportFinance() const {
    long long total_count = finance_dat_.size();
    if (total_count == 0) {
        std::cout << "nothing happened\n";
        return;
    }
    for (long long index = 0; index < total_count; ++index) {
        FinanceRecord record{};
        finance_dat_.get(index, record);
        printFinance(record);
    }
}

void LogsManager::reportEmployee() const {
    bool empty = true;
    std::string last_user;

    operation_idx_.traverseEntry([&](UserID &key, long long index) {
        std::string current_user(key.userid);

        if (current_user != last_user) {
                std::cout << "------------------------------\n";
        }

        OperationRecord record{};
        operation_dat_.get(index, record);
        printOperation(record);

        last_user = current_user;
        empty = false;
    });

    if (empty) {
        std::cout << "nothing happened\n";
    }
}