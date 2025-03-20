#include <iostream>
#include "Personage.h"
#include "Terrain.h"
#include <cmath>
#include "Game.h"
#include <vector>
#include <queue>
#include <map>
#include <set>

using namespace std;
typedef pair<int, int> Pair;

Game::Game(unsigned int terrainWidth, unsigned int terrainHeight)
    : terrain(terrainWidth, terrainHeight)
{
    cout << "Game initialized with terrain size: " << terrainWidth << "x" << terrainHeight << endl;
    personages = vector<Personage>();
    Personage p = Personage();
    personages.push_back(p);
}

void Game::addPersonage(const Personage &p)
{
    personages.push_back(p);
}

const Personage *Game::getPersonage(unsigned int posPersonage)
{
    return &personages.at(posPersonage);
}

const Terrain *Game::getTerrain() const
{
    return &terrain;
}

void Game::update(int x, int y)
{
    // terrain.updateTerrain(x, y);
    for (unsigned int i = 0; i < personages.size(); ++i)
    {
        personages[i].updatePersonage(x, y);
    }
}
