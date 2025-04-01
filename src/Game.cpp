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
        posX = personnage[i].getX();
        posY = personnage[i].getY();
        if (e.sourisClique)
    {

        if ((e.sourisX == posX) && (e.sourisY == posY))
        {
            personnage[i].chosen = true; // ajouter sleep for
        }
        if ((personnage[i].chosen == true) && (e.sourisX != posX) && (e.sourisY != posY))
        {
            
            personnage[i].move(e.sourisX, e.sourisY);
            Terrain.cutForest_onTerrain_newVersion(e);   
            /*if (e.toucheConstuire){
            Terrain::buildHouse_onTerrain(e.sourisX, e.sourisY);}*/
            chosen = false;
        }
    }
       
       //personages[i].updatePersonage(e);
    }
     Terrain.updateForest();

}


void Personage::updatePersonage(Event e)

{
    if (e.sourisClique)
    {
        if ((e.sourisX == m_x) && (e.sourisY == m_y))
        {
            chosen = true; // ajouter sleep for
        }
        if ((chosen == true) && (e.sourisX != m_x) && (e.sourisY != m_y))
        {
            
            move(e.sourisX, e.sourisY);
            Terrain.cutForest_onTerrain_newVersion(e);   
            /*if (e.toucheConstuire){
            Terrain::buildHouse_onTerrain(e.sourisX, e.sourisY);}*/

            chosen = false;
        }
    }
}

<<<<<<< HEAD

Event::Event()
{
    fermer = false;
    sourisClique = false;
    clavierClique = false;
    derniereTouche = 0;
    sourisX = 0;
    sourisY = 0;
}





void Terrain:: cutForest_onTerrain_newVersion(Event e)
{
    if (e.sourisClique)
    {
  if (isValidCase(e.sourisX, e.sourisY)) {
        if (grid[e.sourisX][e.sourisY].cutForest()) {
            wood += 5;
        }
       
    }
    cout<<"wood after cut "<<wood<<endl;
    }
}


void Game::updateTerrain(Event e)
{
    
    Terrain.cutForest_onTerrain_newVersion(e);
}
=======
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
>>>>>>> c687e8a816ff10c380a68d14d1b5d07f5f5a3f68
