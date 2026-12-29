#pragma once


#include <QtCore>
#include <iostream>
#include <sstream>

#include "manager/UsersManager.hpp"
#include "manager/BooksManager.hpp"
#include "manager/LogsManager.hpp"
#include "utils/Error.hpp"
#include "utils/Utils.hpp"

namespace bookstore_gui {

class Capture {
    std::ostringstream stream_;
    std::streambuf* old_;

public:
    Capture() : old_(std::cout.rdbuf(stream_.rdbuf())) {}
    ~Capture() { std::cout.rdbuf(old_); }
    QString text() const { return QString::fromStdString(stream_.str()); }
    Capture(const Capture&) = delete;
    Capture& operator=(const Capture&) = delete;
};

class Backend {
    UsersManager users_;
    BooksManager books_;
    LogsManager logs_;
    LoginStack stack_;

public:
    int privilege() const {
        return stack_.empty() ? 0 : stack_.top().privilege;
    }
    QString user() const {
        return stack_.empty() ? QString() : QString::fromUtf8(stack_.top().userid);
    }
    QString selected() const {
        return stack_.empty() || !stack_.top().has_selected
            ? QString()
            : QString::fromUtf8(stack_.top().selected_isbn);
    }

    QString run(const QStringList& args);
};

} // namespace bookstore_gui
