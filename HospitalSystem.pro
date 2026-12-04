QT += core gui widgets

TARGET = HospitalSystem
TEMPLATE = app
CONFIG += c++11

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

DEFINES += QT_DEPRECATED_WARNINGS

INCLUDEPATH += $$PWD/view

HEADERS += \
    view/loginwidget.h \
    view/welcomewidget.h \
    view/mainwindow.h

SOURCES += \
    main.cpp \
    view/loginwidget.cpp \
    view/welcomewidget.cpp \
    view/mainwindow.cpp
