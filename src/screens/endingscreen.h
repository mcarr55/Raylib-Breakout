#ifndef ENDINGSCREEN_H
#define ENDINGSCREEN_H

#include "../gamestate.h"


struct EndingScreen : GameState{

    using GameState::GameState;

    int currentScore;

    int bestScore;

    EndingScreen(Game *parent, int score, int highScore);

    void update();
    void draw();
    void changeState();
};

#endif