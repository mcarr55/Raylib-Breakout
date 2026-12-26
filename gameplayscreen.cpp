#include "gameplayscreen.h"
#include "raylib.h"


#include "game.h"


#include "player.h"

#include "ball.h"

#include "block.h"

#include "constants.h"

#include <iostream>

struct Game;


GamePlayScreen::GamePlayScreen(){

    //intialize starting variables
    score = 0;

    highScore = 0;
    
    numBlocksDestroyed = 0;

    lives = 3;

    startGame = false;

    gameOver = false;

    elaspedTime = 0.0f;

    timeSinceStart = 0.0f;

    leaveTitleScreen = false;

    needToReset = false;


    //add objects
    //player;

    //ball;

    std::cout << "ran constructor" << std::endl;

    //create blocks
    for (int i = 0; i < Constants::numBlocks; i++) {

        std::cout << "made a block" << std::endl;

        blockItems[i] = {{ 60.0f +(Constants::blockHorizontalOffset * (i % 8) ), ( 60.0f + (Constants::blockVerticalOffset * (i / 8))), Constants::blockWidth, Constants::blockHeight}, 1, GRAY };

        blockItems[i].blocking = 1;     
    }

}

GamePlayScreen::GamePlayScreen(Game *parent){

    gameParent = parent;


    //intialize starting variables
    score = 0;

    highScore = 0;
    
    numBlocksDestroyed = 0;

    lives = 3;

    startGame = false;

    gameOver = false;

    elaspedTime = 0.0f;

    timeSinceStart = 0.0f;

    leaveTitleScreen = false;

    needToReset = false;


    //add objects
    //player;

    //ball;

    std::cout << "ran constructor" << std::endl;

    //create blocks
    for (int i = 0; i < Constants::numBlocks; i++) {

        std::cout << "made a block" << std::endl;

        blockItems[i] = {{ 60.0f +(Constants::blockHorizontalOffset * (i % 8) ), ( 60.0f + (Constants::blockVerticalOffset * (i / 8))), Constants::blockWidth, Constants::blockHeight}, 1, GRAY };

        blockItems[i].blocking = 1;     
    }

}


void GamePlayScreen::update(){

    //update frame time
    float deltaTime = GetFrameTime();

    if (startGame == false) {

        elaspedTime += deltaTime;

        if (elaspedTime >= 3.0f){

            startGame = true;
        }

        if(startGame == false){

            return;
        }
        
    }





    //accumulator logic for fixed timestep
    if (deltaTime > 0.25f) deltaTime = 0.25f; // Cap spike to avoid death spiral

    accumulator += deltaTime;


     while (accumulator >= Constants::FIXED_TIMESTEP) {

        //prevBallPos = ball.position;
                        
        ball.updateBall(this, Constants::FIXED_TIMESTEP, blockItems, &player);

        if (needToReset == true){

            resetGameAfterLife();

        }

        player.updatePlayer(Constants::FIXED_TIMESTEP);


        accumulator -= Constants::FIXED_TIMESTEP;

    }


    //change state if there are no more blocks

}

void GamePlayScreen::draw(){

    BeginDrawing();

        ClearBackground(RAYWHITE);

        //draw blocks
        for (int i = 0; i < Constants::numBlocks; i++) {

            if (blockItems[i].blocking == 1){

                DrawRectangleRec(blockItems[i].rect, blockItems[i].color);

            }
        }

        //draw player
        Rectangle playerRect = { (player.position.x) - 52.5f, (player.position.y) - 15.0f, 100.0f, 15.0f };
        DrawRectangleRec(playerRect, RED);


        //draw ball
        DrawCircleV(ball.position, ball.radius, BLUE);

        //Draw game UI
        DrawText(TextFormat("Score: %d", score), 10, 10, 20, BLACK);
        DrawText(TextFormat("High Score: %d", highScore), 10, 30, 20, BLACK);
        DrawText(TextFormat("Lives: %d", lives), 700, 10, 20, BLACK);
        DrawText(TextFormat("Combo: %d", comboCounter), 700, 30, 20, BLACK);

        //draw score the countdown if we havent started yet
        drawCountdown();


    EndDrawing();

}

void GamePlayScreen::changeState(){



} 


void GamePlayScreen::drawCountdown(){

    if (startGame == false) {

        if (elaspedTime >= 3.0f) {

            DrawText("Start", 400, 200, 40, BLACK);
                            
        }

        else if (elaspedTime >= 2.0f) {

            DrawText("1", 400, 200, 40, BLACK);
                            
        }

        else if (elaspedTime >= 1.0f) {
                            
            DrawText("2", 400, 200, 40, BLACK);

        }

        else if (elaspedTime >= 0.0f) {

            DrawText("3", 400, 200, 40, BLACK);
                            
        }    
    }

}


void GamePlayScreen::resetGameAfterLife(){

    std::cout << "resetting game after life" << std::endl;

    needToReset = false;


    score = score / 2;

    elaspedTime = 0.0f;

    comboCounter = 0;

    // Decrease lives
    lives--;


    if (lives <= 0) {

        // Game over logic
        gameOver = true;

        //currentScreen = SCREEN_END;
    }

    // Reset player position
    player.position = (Vector2){ 400, 400 };

    // Reset ball position and speed
    ball.position = (Vector2){ 400, 300 };
    ball.x_speed = 300;
    ball.y_speed = -300;


    startGame = false;

    needToReset = false;

}