#include "../../include/manager/LogsManager.hpp"
#include "../../include/utils/Error.hpp"

    RecordArray<FinanceRecord> finance_dat_;
    RecordArray<OperationRecord> operation_dat_;
    UnrolledMap<UserID, long long> operation_idx_;
 
LogsManager::LogsManager()
    : finance_dat_("finance.dat"),
      operation_dat_("operation.dat"),
      operation_idx_("operaion.idx") {}
LogsManager::~LogsManager() = default;
    
void LogsManager::appendFinance(const FinanceRecord &record) {
    //TODO
}
void LogsManager::appendOperation(const OperationRecord &record) {
    //TODO
}

bool LogsManager::showLastFinance(long long count) {
    //TODO
}
bool LogsManager::showAllFinance() {
    //TODO
}
bool LogsManager::showAllOperation() {
    //TODO
}

bool LogsManager::reportFinance() {
    //TODO
}
bool LogsManager::reportEmployee(const char *userid) {
    //TODO
}