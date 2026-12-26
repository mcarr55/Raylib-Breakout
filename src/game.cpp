#include "game.h"
#include "raylib.h"

#include "gamestate.h"
struct GameState;


#include "./screens/titlescreen.h"
struct TitleScreen;

#include <stdio.h>


Game::Game(){
    
    currentState = new struct TitleScreen(this);

}

Game::~Game(){

    if (currentState != nullptr){

        delete currentState;

        currentState = nullptr;

    }

}

void Game::runGame(){

    //run game
    while (!WindowShouldClose()){   // Detect window close button or ESC key

        if (currentState != nullptr){

            currentState -> update();

            currentState -> draw();

        }    
    }
}


void Game::changeState(GameState* newState){

    if (currentState != nullptr){

        delete currentState;

        currentState = nullptr;

    }

    currentState = newState;

}