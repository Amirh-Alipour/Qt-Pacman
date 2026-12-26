QT += widgets
CONFIG += console c++11
TARGET = check_game
INCLUDEPATH += ../source
SOURCES += check.cpp ../source/game.cpp ../source/game_entity.cpp ../source/pacman.cpp ../source/ghost.cpp ../source/chasing_strategy.cpp
HEADERS += ../source/game.h
RESOURCES += ../resources.qrc
