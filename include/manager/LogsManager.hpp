#pragma once

#include "../utils/RecordArray.hpp"
#include "../utils/UnrolledMap.hpp"
#include "../Model.hpp"
#include "../Key.hpp"

class LogsManager {
private:
    RecordArray<FinanceRecord> finance_dat_;
    RecordArray<OperationRecord> operation_dat_;
    UnrolledMap<UserID, long long> operation_idx_;
    
public:
    LogsManager();
    ~LogsManager();
    
    void appendFinance(const FinanceRecord &record);
    void appendOperation(const OperationRecord &record);

    bool showLastFinance(long long count);
    bool showAllFinance();
    bool showAllOperation();

    bool reportFinance();
    bool reportEmployee(const char *userid);
};

/*
show finance ([Count])?
log
report finance
report employee
*/