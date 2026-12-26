#include "ball.h"
#include "block.h"
#include "player.h"
#include "constants.h"
#include "gameInfo.h"

#include "raylib.h"


#include "gameplayscreen.h"
#include "gamestate.h"

#include <cmath>

Ball::Ball(){

    position = (Vector2){ 400, 300 };
    
    x_speed = 300;

    y_speed = -300;

    radius = 10.0f;

}



void Ball::updateBall(GamePlayScreen* gamePlayScreen, float deltaTime, Block* blocks, Player* player){

    //move ball
    position.x += x_speed * deltaTime;
    position.y += y_speed * deltaTime;

    // collision with blocks
    for (int i = 0; i < Constants::numBlocks; i++) {
        if (blocks[i].blocking == 0) continue;

        // define block bounds
        float blockLeft = 60.0f + (Constants::blockHorizontalOffset * (i % 8));
        float blockRight = blockLeft + Constants::blockWidth;
        float blockTop = 60.0f + (Constants::blockVerticalOffset * (i / 8));
        float blockBottom = blockTop + Constants::blockHeight;

        // Check AABB vs Circle Overlap
        if (position.x + radius >= blockLeft && 
            position.x - radius <= blockRight &&
            position.y + radius >= blockTop && 
            position.y - radius <= blockBottom) {

            blocks[i].blocking = 0;

            (gamePlayScreen->numBlocksDestroyed)++;

            gamePlayScreen->comboCounter++;

            gamePlayScreen->score += 1000*(gamePlayScreen->comboCounter) + 1;
            if ((gamePlayScreen->score) > (gamePlayScreen->highScore)) {
                gamePlayScreen->highScore = gamePlayScreen->score;
            }

            // calculate overlap depths on both axes
            float overlapLeft = (position.x + radius) - blockLeft;
            float overlapRight = blockRight - (position.x - radius);
            float overlapTop = (position.y + radius) - blockTop;
            float overlapBottom = blockBottom - (position.y - radius);

            float minOverlapX = (overlapLeft < overlapRight) ? overlapLeft : overlapRight;
            float minOverlapY = (overlapTop < overlapBottom) ? overlapTop : overlapBottom;

            // Resolve on the shallowest axis to determine face hit cleanly
            if (minOverlapY < minOverlapX) {
                if (overlapTop < overlapBottom) {
                    // Hit top face -> Force up, snap position outside
                    y_speed = -abs(y_speed);
                    position.y = blockTop - radius;
                } else {
                    // Hit bottom face -> Force down, snap position outside
                    y_speed = abs(y_speed);
                    position.y = blockBottom + radius;
                }
                } else {
                if (overlapLeft < overlapRight) {
                    // Hit left face -> Force left
                    x_speed = -abs(x_speed);
                    position.x = blockLeft - radius;
                    } else {

                    // hit right face -> Force right
                    x_speed = abs(x_speed);
                    position.x = blockRight + radius;
                }
            }
            break;
        }
    }

    //player paddle collision
    float paddleLeft = player->position.x - 52.5f;
    float paddleRight = player->position.x + 52.5f;
    float paddleTop = player->position.y - 15.0f;
    float paddleBottom = player->position.y + 15.0f;

    if (position.x + radius >= paddleLeft && 
        position.x - radius <= paddleRight &&
        position.y + radius >= paddleTop && 
        position.y - radius <= paddleBottom) {

        // snap the ball directly on top of the paddle surface to break sticky cycles
        position.y = paddleTop - radius;

        // calculate relative hit position (-1.0 to 1.0)
        float relativeHit = (position.x - player->position.x) / 52.5f;
        float bounceAngle = relativeHit * 75.0f;

        x_speed = 350.0f * sin(bounceAngle * (PI / 180.0f));

        // force y_speed negative so it always travels upwards (-Y)
        y_speed = -abs(350.0f * cos(bounceAngle * (PI / 180.0f)));

        if (abs(y_speed) < 200.0f) {
            y_speed = -200.0f;
        }

        gamePlayScreen->comboCounter = 0;

    }

    //screen edge collision
    if (position.x - radius <= 0) {
                x_speed = abs(x_speed);
                position.x = radius;
    }   

    else if (position.x + radius >= 800) {
                x_speed = -abs(x_speed);
                position.x = 800 - radius;
    }

    if (position.y - radius <= 0) {
                y_speed = abs(y_speed);
                position.y = radius;
    }

    //falling off the bottom edge
    else if (position.y + radius >= 450) {

        gamePlayScreen -> needToReset = true;

        //resetGameAfterLife(player, ball);
                
    }

}