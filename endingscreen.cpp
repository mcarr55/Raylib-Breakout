#include "endingscreen.h"
#include "raylib.h"

struct Game;


EndingScreen::EndingScreen(Game *parent, int score, int highScore){

    gameParent = parent;

    currentScore = score;

    bestScore = highScore;

}


void EndingScreen::update(){


}

void EndingScreen::draw(){

    BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawText("Game Over", 300, 200, 40, BLACK);

        DrawText(TextFormat("Final Score: %d", currentScore), 300, 250, 20, BLACK);

        DrawText(TextFormat("High Score: %d", bestScore), 300, 280, 20, BLACK);

    EndDrawing();

}

void EndingScreen::changeState(){



} 
