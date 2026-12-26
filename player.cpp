#include "player.h"
#include "raylib.h"


Player::Player(){

    position = (Vector2){ 400, 400 };

    speed = 350.0f; 
}

void Player::updatePlayer(float deltaTime){

    if (IsKeyDown(KEY_LEFT)) {

        position.x -= speed * deltaTime;
    
    }

    if (IsKeyDown(KEY_RIGHT)) {

        position.x += speed * deltaTime;
    }

    //prevent them from corossing sreeen border
    if (position.x - 52.5f < 0.0f) {

        position.x = 52.5f; 
    }

    if (position.x + 52.5f > 800.0f) {

        position.x = 800.0f - 52.5f;
    }
}