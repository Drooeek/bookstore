#pragma once

#include "utils/RecordArray.hpp"
#include "utils/UnrolledMap.hpp"
#include "Model.hpp"
#include "Key.hpp"

class LogsManager {
private:
    RecordArray<FinanceRecord> finance_dat_;
    RecordArray<OperationRecord> operation_dat_;
    UnrolledMap<UserID, long long, long long> operation_idx_;

    void printFinance(const FinanceRecord& record) const;
    void printOperation(const OperationRecord& record) const;
    
    long long work_order_ = 0;
public:
    LogsManager();
    ~LogsManager();
    
    void appendFinance(const FinanceRecord &record);
    void appendOperation(const OperationRecord &record);

    bool showLastFinance(long long count) const;
    void showAllFinance() const;

    void reportOperation() const;
    void reportFinance() const;
    void reportEmployee() const;

    void clear();
};