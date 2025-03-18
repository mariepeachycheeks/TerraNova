#ifndef _GAME_H
#define _GAME_H

#include "Terrain.h"
#include "Personage.h"
#include <vector>

using namespace std;

class Game
{

private:
    vector<Personage> personages;
    Terrain terrain;

public:
    Game();

    // void addPersonage(const Personage& p);
    // void startGame();
};

#endif
