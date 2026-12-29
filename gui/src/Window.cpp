#include "Window.hpp"

namespace bookstore_gui {

Window::Window() {
    resize(850, 600);
    rebuild();
}

QString Window::text(const char* en, const char* zh) const {
    return QString::fromUtf8(chinese_ ? zh : en);
}

void Window::button(const QString& label, std::function<void()> action) {
    auto* b = new QPushButton(label);
    layout_->addWidget(b);
    connect(b, &QPushButton::clicked, this, [action] { action(); });
}

// Every command collects parameters through the same input-dialog helper.
void Window::command(const QString& label, QStringList args,
                     QList<Field> fields, bool rebuildAfter) {
    button(label, [this, label, args, fields, rebuildAfter]() mutable {
        QStringList tokens = args;
        for (const auto& field : fields) {
            bool ok;
            QString value = QInputDialog::getText(
                this, label, field.label,
                field.secret ? QLineEdit::Password : QLineEdit::Normal,
                QString(), &ok);
            if (!ok) return;
            if (args.first() == "su" && tokens.size() == 2 &&
                backend_.privilege() && value.isEmpty()) continue;
            tokens << value;
        }
        if (args.first() == "delete" && QMessageBox::question(this, label,
                text("Delete this account?", "确定删除该账户？")) != QMessageBox::Yes) return;
        execute(tokens, rebuildAfter);
    });
}

void Window::execute(QStringList args, bool rebuildAfter) {
    try {
        QString result = backend_.run(args);
        if (rebuildAfter) rebuild();
        showResult(args, result);
        if (args.first() == "select") output_->setPlainText(text("Selected ISBN: ", "已选 ISBN：") + backend_.selected());
    } catch (const Error& e) {
        QMessageBox::warning(this, text("Error", "错误"),
                             QString::fromStdString(e.message()));
    } catch (const std::exception&) {
        QMessageBox::warning(this, text("Error", "错误"),
                             text("Backend error", "后端异常"));
    }
}

// Keep CLI output, but never expose credential-bearing log details.
void Window::showResult(const QStringList& args, const QString& result) {
    QString displayed = result;
    if (args.first() == "log" || args == QStringList{"report", "employee"}) {
        displayed.clear();
        for (const auto& line : result.split('\n')) {
            auto match = QRegularExpression(R"(^([^:]+):\s*(\S+)(?:\s+(.*))?$)").match(line);
            const QStringList safe{"logout", "delete", "show", "buy", "select",
                                   "modify", "import", "log", "report"};
            if (line.trimmed().isEmpty() || line.startsWith("---"))
                displayed += line + "\n";
            else if (match.hasMatch())
                displayed += match.captured(1) + ": " + match.captured(2) + " " +
                    (safe.contains(match.captured(2)) ? match.captured(3) :
                     text("[details hidden]", "[详情已隐藏]")) + "\n";
            else
                displayed += text("[unrecognized record hidden]\n", "[未识别记录已隐藏]\n");
        }
    }
    output_->setPlainText(displayed.isEmpty() ? text("OK", "操作成功") : displayed);
}

void Window::rebuild() {
    if (auto* old = takeCentralWidget()) old->deleteLater();
    auto* page = new QWidget;
    setCentralWidget(page);
    setWindowTitle(text("Bookstore", "书店"));
    auto* outer = new QHBoxLayout(page);
    auto* panel = new QWidget;
    layout_ = new QVBoxLayout(panel);
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(panel);
    outer->addWidget(scroll);
    output_ = new QPlainTextEdit;
    output_->setReadOnly(true);
    outer->addWidget(output_, 1);

    auto* language = new QComboBox;
    language->addItems({"English", u8"简体中文"});
    language->setCurrentIndex(chinese_ ? 1 : 0);
    layout_->addWidget(language);
    connect(language, &QComboBox::currentIndexChanged, this, [this](int index) {
        chinese_ = index == 1;
        rebuild();
    });

    const int level = backend_.privilege();
    const Field id{text("User ID", "用户 ID")};
    const Field password{text("Password", "密码"), true};
    const Field isbn{"ISBN"};
    const Field quantity{text("Quantity", "数量")};
    layout_->addWidget(new QLabel(level ? backend_.user() : text("Welcome", "欢迎")));
    command(text("Sign in", "登录"), {"su"}, {id, password}, true);
    command(text("Register", "注册"), {"register"},
            {id, password, {text("Name", "用户名")}});

    if (level >= 1) {
        command(text("Logout", "退出"), {"logout"}, {}, true);
        command(text("Change password", "修改密码"), {"passwd"},
                {id, password, {text("New password", "新密码"), true}});
        command(text("Show books", "查看图书"), {"show"});
        // The search argument follows the original CLI syntax.
        command(text("Search books", "检索图书"), {"show"},
                {{text("Filter (e.g. -ISBN=10001 or -name=\"Book\")",
                       "条件（如 -ISBN=10001 或 -name=\"Book\"）")}});
        command(text("Buy", "购买"), {"buy"}, {isbn, quantity});
    }
    if (level >= 3) {
        command(text("Create account", "创建账户"), {"useradd"},
                {id, password, {text("Privilege", "权限")}, {text("Name", "用户名")}});
        command(text("Select / create book", "选择 / 新建图书"), {"select"}, {isbn});
        // This basic UI submits one changed field at a time.
        command(text("Modify book", "修改图书"), {"modify"},
                {{text("Field (e.g. -price=20.00)", "字段（如 -price=20.00）")}});
        command(text("Import", "进货"), {"import"},
                {quantity, {text("Total cost", "总成本")}});
        output_->setPlainText(text("Selected ISBN: ", "已选 ISBN：") + backend_.selected());
    }
    if (level >= 7) {
        command(text("Reset password", "重置密码"), {"passwd"}, {id, password});
        command(text("Delete account", "删除账户"), {"delete"}, {id});
        command(text("Finance", "财务汇总"), {"show", "finance"});
        command(text("Recent finance", "最近财务"), {"show", "finance"},
                {{text("Count", "笔数")}});
        command(text("Finance report", "财务报告"), {"report", "finance"});
        command(text("Employee report", "员工报告"), {"report", "employee"});
        command(text("Audit log", "操作日志"), {"log"});
    }
    layout_->addStretch();
}

}  // namespace bookstore_gui
