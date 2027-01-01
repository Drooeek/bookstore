#include "commands/BookCommands.hpp"
#include "utils/Error.hpp"
#include "utils/Utils.hpp"
#include <cstdio>
#include <cstring>
#include <iostream>

void BookCommands::execute(const BookCommand &command,
                           LoginStack &login_stack,
                           BooksManager &books_manager,
                           LogsManager &logs_manager) {
    LoginFrame current_user{};
    if (!login_stack.empty()) {
        current_user = login_stack.top(); 
    }

    switch (command.type) {
        case BookCommandType::kShow : {
            if (current_user.privilege < 1) {
                throw Error("permission denied");
            }

            if (command.mask & BookMask::kISBN) {
                books_manager.showByISBN(command.isbn);
            } else if (command.mask & BookMask::kName) {
                books_manager.showByBookName(command.name);
            } else if (command.mask & BookMask::kAuthor) {
                books_manager.showByAuthor(command.author);
            } else if (command.mask & BookMask::kKeyword) {
                books_manager.showByKeyword(command.keyword);
            } else {
                books_manager.showAllBook();
            }
            break;
        }
        case BookCommandType::kSelect : {
            if (current_user.privilege < 3) {
                throw Error("permission denied");
            }
            books_manager.selectBook(command.isbn);
            strcpy(current_user.selected_isbn, command.isbn);
            current_user.has_selected = true;
            login_stack.pop();
            login_stack.push(current_user);
            break;
        }
        case BookCommandType::kBuy : {
            if (current_user.privilege < 1) {
                throw Error("permission denied");
            }
            Book book{};
            if(!books_manager.findByISBN(command.isbn, book)) {
                throw Error("book not found");
            }
            if (!books_manager.buyBook(command.isbn, command.quantity)) {
                throw Error("understock");
            }

            OperationRecord operation_record{};
            strcpy(operation_record.userid, current_user.userid);
            strcpy(operation_record.operation, "buy");
            sprintf(operation_record.detail,
                    "isbn=%s quantity=%lld",
                    command.isbn, command.quantity);
            logs_manager.appendOperation(operation_record);

            FinanceRecord finance_record{};
            finance_record.is_income = true;
            finance_record.amount = book.price * command.quantity;
            strcpy(finance_record.isbn, command.isbn);
            finance_record.quantity = command.quantity;
            logs_manager.appendFinance(finance_record);

            std::cout << Utils::amountToString(finance_record.amount) << '\n';

            break;
        }
        case BookCommandType::kModify : {
            if (current_user.privilege < 3) {
                throw Error("permission denied");
            }
            if (!current_user.has_selected) {
                throw Error("no selected");
            }
            Book book;
            books_manager.findByISBN(current_user.selected_isbn, book);
            char old_isbn[21];
            strcpy(old_isbn, current_user.selected_isbn);
            
            OperationRecord operation_record{};
            strcpy(operation_record.userid, current_user.userid);
            strcpy(operation_record.operation, "modify");
            operation_record.detail[0] = '\0';

            char head_buf[32];
            sprintf(head_buf, "isbn=%s to ", old_isbn);
            strcat(operation_record.detail, head_buf);
            bool first = true;

            if (command.mask & BookMask::kISBN) {
                if (strcmp(command.isbn, book.isbn) == 0) {
                    throw Error("isbn unchanged");
                }
                Book dup{};
                if (books_manager.findByISBN(command.isbn, dup)) {
                    throw Error("isbn exists");
                }
                strcpy(book.isbn, command.isbn);

                char buf[256];
                sprintf(buf, "isbn=%s", command.isbn);
                if (!first) strcat(operation_record.detail, " ");
                strcat(operation_record.detail, buf);
                first = false;
            }
            if (command.mask & BookMask::kName) {
                strcpy(book.bookname, command.name);
                char buf[256];
                sprintf(buf, "name=\"%s\"", command.name);
                if (!first) strcat(operation_record.detail, " ");
                strcat(operation_record.detail, buf);
                first = false;
            }
            if (command.mask & BookMask::kAuthor) {
                strcpy(book.author, command.author);
                char buf[256];
                sprintf(buf, "author=\"%s\"", command.author);
                if (!first) strcat(operation_record.detail, " ");
                strcat(operation_record.detail, buf);
                first = false;
            }
            if (command.mask & BookMask::kKeyword) {
                strcpy(book.keyword, command.keyword);
                char buf[256];
                sprintf(buf, "keyword=\"%s\"", command.keyword);
                if (!first) strcat(operation_record.detail, " ");
                strcat(operation_record.detail, buf);
                first = false;
            }
            if (command.mask & BookMask::kPrice) {
                book.price = command.price;
                char buf[128];
                sprintf(buf, "price=%lld", command.price);
                if (!first) strcat(operation_record.detail, " ");
                strcat(operation_record.detail, buf);
                first = false;
            }

            books_manager.modifyBook(current_user.selected_isbn, book);
            login_stack.renameSelected(old_isbn, book.isbn);

            operation_record.is_work = true;
            logs_manager.appendOperation(operation_record);

            break;
        }
        case BookCommandType::kImport : {
            if (current_user.privilege < 3) {
                throw Error("permission denied");
            }
            if (!current_user.has_selected) {
                throw Error("no selected");
            }
            if (command.total_cost <= 0) {
                throw Error("bad total cost");
            }
            books_manager.importBook(current_user.selected_isbn, command.quantity);

            OperationRecord operation_record{};
            strcpy(operation_record.userid, current_user.userid);
            strcpy(operation_record.operation, "import");
            sprintf(operation_record.detail,
                    "isbn=%s quantity=%lld",
                    current_user.selected_isbn, command.quantity);
            operation_record.is_work = true;
            logs_manager.appendOperation(operation_record);

            FinanceRecord finance_record{};
            finance_record.is_income = false;
            finance_record.amount = command.total_cost;
            strcpy(finance_record.isbn, current_user.selected_isbn);
            finance_record.quantity = command.quantity;
            logs_manager.appendFinance(finance_record);
            
            break;
        }
        case BookCommandType::kClear : {
            if (current_user.privilege < 7) {
                throw Error("permission denied");
            }
            books_manager.clear();

            break;
        }
    }
}