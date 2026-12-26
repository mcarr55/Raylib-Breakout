#include "raylib.h"
#include "game.h"

int main(){

    // Initialization
    const int screenWidth = 800;

    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Raylib Breakout Game");

    SetTargetFPS(60);          
    


    Game game;

    game.runGame();
}