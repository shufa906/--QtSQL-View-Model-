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
    model/patientrepository.h \
    model/historyrepository.h \
    view/connectiondialog.h \
    view/loginwidget.h \
    view/welcomewidget.h \
    view/patientdelegate.h \
    view/patientdialog.h \
    view/patientwidget.h \
    view/doctorwidget.h \
    view/departmentwidget.h \
    view/historywidget.h \
    view/mainwindow.h

SOURCES += \
    main.cpp \
    model/database.cpp \
    model/userrepository.cpp \
    model/patientrepository.cpp \
    model/historyrepository.cpp \
    view/connectiondialog.cpp \
    view/loginwidget.cpp \
    view/welcomewidget.cpp \
    view/patientdelegate.cpp \
    view/patientdialog.cpp \
    view/patientwidget.cpp \
    view/doctorwidget.cpp \
    view/departmentwidget.cpp \
    view/historywidget.cpp \
    view/mainwindow.cpp
