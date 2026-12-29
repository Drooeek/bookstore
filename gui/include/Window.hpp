#pragma once

#include <QtWidgets>
#include <functional>
#include "Backend.hpp"

namespace bookstore_gui {

struct Field {
    QString label;
    bool secret = false;
};

class Window : public QMainWindow {
public:
    Window();

private:
    Backend backend_;
    bool chinese_ = false;
    QVBoxLayout* layout_ = nullptr;
    QPlainTextEdit* output_ = nullptr;

    QString text(const char* en, const char* zh) const;
    void rebuild();
    void button(const QString& label, std::function<void()> action);
    void command(const QString& label, QStringList args,
                 QList<Field> fields = {}, bool rebuildAfter = false);
    void execute(QStringList args, bool rebuildAfter = false);
    void showResult(const QStringList& args, const QString& result);
};

}  // namespace bookstore_gui
