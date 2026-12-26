#include <QApplication>
#include "game.h"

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
    return 0;
}
