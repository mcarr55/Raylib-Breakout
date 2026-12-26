#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

struct Player {

    Vector2 position;

    float speed;

    void updatePlayer(float deltaTime);

    Player();

};


#endif