QT += testlib
QT -= gui

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

SOURCES +=  \
            tst_syntaxtestsclass.cpp \
            ../IIB_BWTI2/SyntaxAnalysis.h \
            ../IIB_BWTI2/SecondLex.h
