QT += core gui sql widgets

TARGET = HospitalSystem
TEMPLATE = app
CONFIG += c++11

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

DEFINES += QT_DEPRECATED_WARNINGS

INCLUDEPATH += $$PWD/model $$PWD/view

HEADERS += \
    model/database.h \
    model/userrepository.h \
    view/connectiondialog.h \
    view/loginwidget.h \
    view/welcomewidget.h \
    view/mainwindow.h

SOURCES += \
    main.cpp \
    model/database.cpp \
    model/userrepository.cpp \
    view/connectiondialog.cpp \
    view/loginwidget.cpp \
    view/welcomewidget.cpp \
    view/mainwindow.cpp
