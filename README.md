# Qt Pacman

[![Qt build and checks](https://github.com/Amirh-Alipour/Qt-Pacman/actions/workflows/qt.yml/badge.svg)](https://github.com/Amirh-Alipour/Qt-Pacman/actions/workflows/qt.yml)

A C++11 and Qt Widgets maze game with timer-driven movement and four chase strategies. The main design problem is timing. Keyboard events arrive between tiles, but a turn has to wait until the sprite lines up with an open path.

To see the difference, press **Up** just before a corner and release it. The player remembers the request and turns at the next opening.

[Movement logic](source/pacman.cpp#L152) · [Target selection](source/chasing_strategy.cpp) · [Automated checks](#checks) · [Project history](CHANGELOG.md)

## Build and play

Open [Pac-Man-Game.pro](Pac-Man-Game.pro) in Qt Creator with a Qt 5.15 desktop kit, or run the following from the repository root on Ubuntu 24.04.

~~~sh
sudo apt-get install build-essential qtbase5-dev qt5-qmake
mkdir -p build
cd build
qmake ../Pac-Man-Game.pro
make -j2
./Pac-Man-Game
~~~

Use **W A S D** or **arrow keys** to steer. Clear 269 dots and 8 power pellets to win. A dot adds 10 points, a power pellet adds 50, and catching an opponent in panic mode adds 200. Contact with a normal opponent ends the round. Relaunch the application to play again.

## Getting a turn to feel right

I wanted the player to be able to press a key a little early. If I applied every keypress immediately, a turn halfway between two tiles could take the player into a wall. Ignoring the key until the next junction would make the controls feel unresponsive.

In [`Pacman::move()`](source/pacman.cpp), I keep two directions. `dir` says where the player is moving and `nextDir` holds the requested turn. While moving right, for example, the player keeps going until the sprite lines up with a column and the tile above is open. That's when the queued **Up** takes effect.

The ghosts use the same maze but choose different targets. One example is [`strategy4`](source/chasing_strategy.cpp). It chases the player until the distance drops below ten tiles, then heads toward tile `(2, 2)`. You can see the change just when you'd expect it to close in.

### What happens exactly ten tiles away?

Consider an opponent six tiles across and eight tiles down from the player. The distance is ten, so the opponent should keep chasing. The [earlier calculation](https://github.com/Amirh-Alipour/Qt-Pacman/commit/502e494944289af74ad4245e60370241ca33b2c3) used `^`, which means bitwise XOR in C++. That gave `(6 ^ 2) + (8 ^ 2) = 14` and sent the opponent away too early.

The current [distance check](source/chasing_strategy.cpp#L43-L51) compares the squared distance with 100. Here the sum is 36 + 64, so the strict less-than condition is false. The [offscreen test](tests/check.cpp) covers a near and a distant position. This exact boundary is a worked example.

## Code map

| Component | Responsibility |
|---|---|
| [MainWindow](source/mainwindow.cpp) | Keyboard input, score and end states |
| [Game](source/game.cpp) | Loads the 29 × 20 grid, schedules movement and tracks remaining items |
| [Player](source/pacman.cpp) | Queues turns, checks walls and consumes tiles |
| [Ghost](source/ghost.cpp) | Switches between chase, panic and return behavior |
| [Target selection](source/chasing_strategy.cpp) | Four strategies, including direct pursuit and a distance-dependent retreat |

The scene owns moving characters. The grid holds stationary tiles, so crossing a previously cleared cell does not leave extra pointers to the player. Qt embeds the [map and images](resources.qrc) in the executable.

## Checks

From the repository root, run the map check with Python 3 and the C++ checks with Qt.

~~~sh
python3 tests/check_assets.py
mkdir -p checks
cd checks
qmake ../tests/check.pro
make -j2
QT_QPA_PLATFORM=offscreen ./check_game
~~~

The Python check compares the resource manifest with the files on disk and searches the maze for unreachable collectibles. The offscreen check covers scene construction, starting positions, scoring, target selection and shutdown.

For a manual check, approach the same corner twice. Press **Up** just before it the first time, then wait until you've passed it the second time. The first turn should work. The second should wait for the next opening. The [offscreen test](tests/check.cpp) queues Up one pixel before or after column 20 on row 18. It checks every step until the turn at column 20 or 22. The manual check still covers keyboard event delivery and timer behavior.
