#include "Window.hpp"

int main(int argc, char* argv[]) {
    qputenv("QT_SCALE_FACTOR", "1.5");
    QApplication app(argc, argv);
    QApplication::setFont(QFont("Noto Sans CJK SC", 10));
    bookstore_gui::Window window;
    window.show();
    return app.exec();
}
