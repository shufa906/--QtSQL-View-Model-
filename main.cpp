#include "loginwidget.h"

#include <QApplication>
#include <QFont>
#include <QLibraryInfo>
#include <QTranslator>

int main(int argc, char *argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("HospitalSystem"));
    app.setOrganizationName(QStringLiteral("DGUT"));

    QTranslator qtTranslator;
    if (qtTranslator.load(QStringLiteral("qt_zh_CN"),
                          QLibraryInfo::location(QLibraryInfo::TranslationsPath)))
        app.installTranslator(&qtTranslator);

    QFont font(QStringLiteral("Microsoft YaHei"));
    font.setPointSize(10);
    app.setFont(font);

    // 全局样式表：后面各个页面只摆控件，风格统一由这里控制
    app.setStyleSheet(QStringLiteral(
            "QWidget{background:#f4f6f9;color:#233;}"
            "QLineEdit,QComboBox,QDateEdit,QSpinBox,QDoubleSpinBox{background:#ffffff;"
            "border:1px solid #cdd6e0;border-radius:4px;padding:4px 6px;min-height:22px;}"
            "QLineEdit:focus,QComboBox:focus,QDateEdit:focus{border:1px solid #2c7be5;}"
            "QPushButton{background:#eef3fa;border:1px solid #d3dce8;border-radius:4px;"
            "padding:6px 16px;color:#22364a;}"
            "QPushButton:hover{background:#e2ebf8;border-color:#b9cbe3;}"
            "QTableView{background:#ffffff;border:1px solid #dfe6ee;gridline-color:#e8edf4;"
            "selection-background-color:#dcebfd;selection-color:#123;}"
            "QHeaderView::section{background:#f0f4f9;border:none;border-right:1px solid #e0e7f0;"
            "border-bottom:1px solid #dbe3ed;padding:6px;color:#31485e;}"
            "QToolBar{spacing:4px;}"));

    LoginWidget login;
    login.setWindowTitle(QStringLiteral("医院诊疗系统 — 2024414300111 林家威"));
    login.resize(900, 620);
    login.show();

    return app.exec();
}
