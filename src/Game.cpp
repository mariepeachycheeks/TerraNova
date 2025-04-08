#include <iostream>
#include "Personage.h"
#include "Terrain.h"
#include <cmath>
#include "Game.h"
#include <vector>
#include <queue>
#include <map>
#include <set>
#include "Events.h"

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

void Game::addMaison(const Maison &m)
{
    maisons.push_back(m);
}

Personage *Game::getPersonage(unsigned int posPersonage)
{
    return &personages.at(posPersonage);
}

Personage *Game::getPersonage(int xPos, int yPos)
{

    Personage p;
    int x, y;
    for (unsigned int i = 0; i < personages.size(); ++i)
    {
        x = personages[i].getX();
        y = personages[i].getY();
        if (x == xPos && y == yPos)
        {
            return &personages.at(i);
        }
    }
}

Terrain *Game::getTerrain()
{
    return &terrain;
}

void Game::update(Event e)
{
    // cout << "Game update" << endl;
    terrain.updateTerrain(e, getPersonages());
    terrain.updateForest();
    if (e.personageInCreation)
    {
        e.homeMenuIsOpen = false;
        Personage p1(e.sourisX, e.sourisY);
        addPersonage(p1);
        e.personageInCreation = false;
        e.sourisClique = false;
        e.sourisX = NULL;
        e.sourisY = NULL;
    }
    for (unsigned int i = 0; i < personages.size(); ++i)
    {
        int posX, posY;
        posX = personages[i].getX();
        posY = personages[i].getY();
        personages[i].updatePersonage(e);
    }
    if (e.homeInConstruction)
    {
        if (e.sourisClique)
        {
            // Terrain *t = getTerrain();
            terrain.buildHouse_onTerrain(e.sourisX, e.sourisY);
            Maison m(e.sourisX, e.sourisY);
            addMaison(m);
            e.homeInConstruction = false;
            e.sourisClique = false;
            // t = nullptr;
        }
    }
}

unsigned int Game::getXTerrain()
{
    return terrain.getDimX();
}

unsigned int Game::getYTerrain()
{
    return terrain.getDimY();
}

unsigned int Game::quantitePersonages()
{
    return personages.size();
}