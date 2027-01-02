#include "Window.hpp"

namespace bookstore_gui {

Window::Window() {
    resize(1000, 600);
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

void Window::showResult(const QStringList& args, const QString& result) {
    QString displayed = result;
    output_->setPlainText(displayed.isEmpty() ? text("OK", "操作成功") : displayed);
}

void Window::rebuild() {
    if (auto* old = takeCentralWidget()) old->deleteLater();
    auto* page = new QWidget;
    setCentralWidget(page);
    setWindowTitle(text("Bookstore", "书店"));
    page->setStyleSheet(R"(
        QWidget {
            background-color: #f7f8fa;
            color: #263445;
            font-family: "Noto Sans CJK SC";
            font-size: 10pt;
        }

        QLabel {
            color: #263445;
            background: transparent;
        }

        QPushButton {
            background-color: #245c53;
            color: #ffffff;
            border: 1px solid #245c53;
            border-radius: 7px;
            padding: 9px 18px;
            min-width: 130px;
        }

        QPushButton:hover {
            background-color: #32786c;
            border-color: #32786c;
        }

        QPushButton:pressed {
            background-color: #193f39;
            border-color: #193f39;
        }

        QComboBox {
            background-color: #ffffff;
            border: 1px solid #d5dedb;
            border-radius: 5px;
            padding: 5px 10px;
            min-width: 100px;
        }

        QComboBox:hover {
            border-color: #398578;
        }

        QScrollArea {
            border: none;
            background: transparent;
        }

        QPlainTextEdit {
            background-color: #ffffff;
            border: 1px solid #e0e5e8;
            border-radius: 7px;
            padding: 8px;
            selection-background-color: #398578;
        }
    )");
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

    auto* welcome = new QLabel(level ? ('\n' + backend_.user() + '\n') : text("\nWelcome to Bookstore\n", "\n欢迎来到书店\n"));
    QFont welcomeFont = welcome->font();
    welcomeFont.setPointSize(36);
    welcomeFont.setBold(true);
    welcome->setFont(welcomeFont);
    welcome->setAlignment(Qt::AlignCenter);

    layout_->addWidget(welcome);
    command(text("Sign in", "登录"), {"su"}, {id, password}, true);
    command(text("Register", "注册"), {"register"},
            {id, password, {text("Name", "用户名")}});

    if (level == 0) {
        output_->hide();
    } else {
        output_->show();
    }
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
