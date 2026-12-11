#include "BookshopApp.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    app.setStyle("Fusion");
    app.setStyleSheet(
        "QMainWindow { background: #f4f6f9; }"
        "QTabWidget::pane { border: 1px solid #cbd5e1; background: white; }"
        "QTabBar::tab { padding: 10px 22px; background: #e2e8f0; }"
        "QTabBar::tab:selected { background: #ffffff; color: #1d4f91; }"
        "QPushButton { background: #2563a6; color: white; padding: 8px 14px; border-radius: 4px; }"
        "QPushButton:hover { background: #174b82; }"
        "QLineEdit, QComboBox { padding: 7px; border: 1px solid #cbd5e1; border-radius: 4px; }"
        "QTableWidget { background: white; gridline-color: #dbe2ea; }"
        "QHeaderView::section { background: #24476b; color: white; padding: 7px; }"
    );

    BookshopApp window;
    return app.exec();
}
