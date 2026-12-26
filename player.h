#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

//typedef enum ScreenState : int;

struct Player {

    Vector2 position;

    float speed;

    void updatePlayer(float deltaTime);



    Player();


};


#endif