QT += testlib gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle


TEMPLATE = app

SOURCES +=  \
            tst_testlex.cpp \
            ../IIB_BWTI2/mainwindow.cpp
            ../IIB_BWTI2/SecondLex.h

HEADERS +=  \
            ../IIB_BWTI2/mainwindow.h

FORMS +=    \
            ../IIB_BWTI2/mainwindow.ui
