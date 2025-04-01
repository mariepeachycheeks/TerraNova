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

    // terrain.updateTerrain(x, y);
    for (unsigned int i = 0; i < personages.size(); ++i)
    {
        int posX, posY;
        posX = personages[i].getX();
        posY = personages[i].getY();
        if (e.sourisClique)
        {

            if ((e.sourisX == posX) && (e.sourisY == posY))
            {
                personages[i].chosen = true; // ajouter sleep for
            }
            if ((personages[i].chosen == true) && (e.sourisX != posX) && (e.sourisY != posY))
            {

                personages[i].move(e.sourisX, e.sourisY);
                terrain.cutForest_onTerrain_newVersion(e);
                /*if (e.toucheConstuire){
                terrain::buildHouse_onTerrain(e.sourisX, e.sourisY);}*/
                personages[i].chosen = false;
                cout << i << " " << personages[i].chosen << endl;
            }
        }

        // personages[i].updatePersonage(e);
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