#ifndef BALL_H
#define BALL_H

#include "raylib.h"
#include "constants.h"

struct Player;
struct Block;
struct GameInfo;
enum ScreenState : int;

struct GamePlayScreen;


struct Ball{

    Vector2 position;

    int blocking;

    Color color;

    float x_speed;

    float y_speed;

    float radius;

    void updateBall(GamePlayScreen* gamePlayScreen, float deltaTime, Block* blocks, Player* player);


    Ball();

};



#endif // BALL_H