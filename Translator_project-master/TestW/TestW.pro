QT += testlib gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

SOURCES +=  \
            tst_whitetest.cpp \
            ../IIB_BWTI2/mainwindow.cpp

HEADERS +=  \
            ../IIB_BWTI2/mainwindow.h

FORMS +=    \
            ../IIB_BWTI2/mainwindow.ui

