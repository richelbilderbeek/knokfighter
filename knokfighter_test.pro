# Tests of KnokFighter
#
# To build and run the tests:
#
#   qmake6 knokfighter_test.pro
#   make
#   ./knokfighter_test

lessThan(QT_MAJOR_VERSION, 6): error("KnokFighter needs Qt 6")

TEMPLATE = app
TARGET = knokfighter_test

include(knokfighter.pri)

QT += testlib
CONFIG += console
CONFIG -= app_bundle

SOURCES += knokfighter_test.cpp
