# KnokFighter
#
# To build and run the game:
#
#   qmake6 knokfighter.pro
#   make
#   ./knokfighter

lessThan(QT_MAJOR_VERSION, 6): error("KnokFighter needs Qt 6")

TEMPLATE = app
TARGET = knokfighter

include(knokfighter.pri)

SOURCES += qtmain.cpp
