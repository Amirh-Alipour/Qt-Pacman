#include <QApplication>
#include "game.h"

// On row 18 the first two upward exits to the right of spawn are at 20 and 22.
static bool queuedTurn(int offset, int exitColumn)
{
    Game scene(0, 0, 29, 20, ":/game_objects/map_objects/map.txt");
    scene.start();
    scene.stop();
    auto player = scene.pacman;
    const int width = GameEntity::Width;
    const int firstExit = 20 * width;
    const int y = 18 * width;
    for (int x = 14 * width; x < firstExit + offset; ++x)
        player->move();
    if (player->pos() != QPointF(firstExit + offset, y))
        return false;

    player->setNextDir(GameEntity::Up);
    for (int x = firstExit + offset; x < exitColumn * width; ++x) {
        player->move();
        if (player->getDir() != GameEntity::Right || player->pos() != QPointF(x + 1, y))
            return false;
    }
    player->move();
    return player->getDir() == GameEntity::Up
        && player->pos() == QPointF(exitColumn * width, y - 1);
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    Game scene(0, 0, 29, 20, ":/game_objects/map_objects/map.txt");
    auto player = scene.pacman;
    if (player->get_x() != 14 || player->get_y() != 18 || player->pixmap().isNull())
        return 1;
    auto orange = scene.ghost[Ghost::Clyde];
    if (strategy4(orange) != qMakePair(2 - orange->get_x(), 2 - orange->get_y()))
        return 2;
    scene.start();
    scene.stop();
    for (int i = 0; i <= GameEntity::Width; ++i)
        player->move();
    if (scene.getScore() != BALL_SCORE || scene.map[18][15]->getType() != GameEntity::Blank)
        return 3;
    for (int i = 0; i < 12 * GameEntity::Width; ++i)
        player->move();
    if (scene.getScore() != 12 * BALL_SCORE + POWERPELLET_SCORE)
        return 4;
    if (strategy4(orange) != qMakePair(27 - orange->get_x(), 18 - orange->get_y()))
        return 5;
    if (!queuedTurn(-1, 20)) {
        qCritical("Early turn did not take the first opening");
        return 6;
    }
    if (!queuedTurn(1, 22)) {
        qCritical("Late turn did not wait for the next opening");
        return 7;
    }
    return 0;
}
