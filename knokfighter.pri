# The code shared by the game and its tests

QT += core gui widgets
CONFIG += c++17
!msvc: QMAKE_CXXFLAGS += -Wall -Wextra -Werror

# Qt Multimedia is not available for WebAssembly:
# the browser version uses the browser to play sounds
!wasm {
  QT += multimedia
  RESOURCES += knokfighter_sounds.qrc
}

HEADERS += \
  fighter.h \
  qtknokfighterwidget.h

SOURCES += \
  fighter.cpp \
  qtknokfighterwidget.cpp

RESOURCES += knokfighter.qrc
