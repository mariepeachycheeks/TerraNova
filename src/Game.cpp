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
#include "Tsunami.h"
#include <time.h>
#include <ctime>

using namespace std;
typedef pair<int, int> Pair;

Game::Game(unsigned int terrainWidth, unsigned int terrainHeight, unsigned int tS)
    : terrain(terrainWidth, terrainHeight) , tsunami(terrainWidth-1, terrainHeight-1)
{
    cout << "Game initialized with terrain size: " << terrainWidth << "x" << terrainHeight << endl;
    tailleSprite = tS;
    tailleX = terrainWidth;
    tailleY = terrainHeight;
    personages = vector<Personage>();
    Personage p = Personage(10, 13);
    personages.push_back(p);
    clocks = clock();
    chronTsunami.defineInterval(300000);
    chronAttackEnemies.defineInterval(200000);
    chronDureeAttack.defineInterval(202000);
    chronDureeTsunami.defineInterval(302000);
}

void Game::addPersonage(const Personage &p)
{
    personages.push_back(p);
    terrain.minusMais();
}

void Game::addMaison(const Maison &m)
{
    cout << "maison added" << endl;
    maisons.push_back(m);
}
const vector<Maison> *Game::getMaison() const
{
    return &maisons;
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

Personage *Game::getEnemies(unsigned int posEnemies)
{
    return &enemies.at(posEnemies);
}

Personage *Game::getEnemi(int xPos, int yPos)
{
    Personage p;
    int x, y;
    for (unsigned int i = 0; i < enemies.size(); ++i)
    {
        x = enemies[i].getX();
        y = enemies[i].getY();
        if (x == xPos && y == yPos)
        {
            return &enemies.at(i);
        }
    }
}

unsigned int Game::quantiteEnemis()
{
    return enemies.size();
}

Terrain *Game::getTerrain()
{
    return &terrain;
}

Tsunami *Game::getTsunami()
{
    return &tsunami;
}

bool Game::retrouverMaison(int x, int y)
{
    Terrain *t = getTerrain();
    Case definer = t->getCase_FromTerrain(x, y);
    if (definer.getType() == Case::Terre && definer.getOccupationType() == Case::Maison)
    {
        return true;
    }
    return false;
}

void Game::update(Event &e)
{

    terrain.updateTerrain(e, getPersonages());
    tsunami.update();
    
    // BOUGER PERSONAGE
    for (unsigned int i = 0; i < personages.size(); ++i)
    {
        int posX, posY;
        posX = personages[i].getX();
        posY = personages[i].getY();
        if (posX == tsunami.getX())
            personages.erase(personages.begin()+i); 
        personages[i].updatePersonage(e, getMaison(), getTerrain());
    }

    // ACTION DES TOUCHES
    if (e.clavierClique)
    {
        switch (e.derniereTouche)
        {
        case 'm':
            // OPEN MENU
            e.homeInConstruction = false;
            e.menuOpen = !e.menuOpen;
            e.homeInConstruction = !e.homeInConstruction;
            break;
        default:
            break;
        }
    }

    // ACTIONS AVEC CLIQUE SURIS
    if (e.sourisClique)
    {

        // VERIFICATION SI ON CLIQUE SUR LA MAISON
        if (e.homeMenuIsOpen == false)
        {
            e.homeMenuIsOpen = retrouverMaison(e.sourisX, e.sourisY);
        }
    }

    // CREE PERSONAGE
    if (e.personageInCreation)
    {
        if (e.sourisClique)
        {
            e.homeMenuIsOpen = false;
            Personage p1(e.sourisX, e.sourisY);
            if(terrain.getMais()>=30)
            addPersonage(p1);
           // terrain.minusMais();
            e.personageInCreation = false;
            e.sourisClique = false;
            e.sourisX = NULL;
            e.sourisY = NULL;
            cout << "pers cr";
        }
    }

    // CONSTRUIR MAISON
    if (e.homeInConstruction)
    {
        if (e.sourisClique)
        {
            // Terrain *t = getTerrain();
            terrain.buildHouse_onTerrain(e.sourisX, e.sourisY);
            //  terrain.raiseMais_onTerrain(e.sourisX, e.sourisY); ya vstavila ce tut bo poki nema okremoho menu dlya raiseMais
            Maison m(e.sourisX, e.sourisY);
            addMaison(m);
            e.homeInConstruction = false;
            e.sourisClique = false;
            e.sourisX = NULL;
            e.sourisY = NULL;
            // t = nullptr;
        }
    }

    // ACTION POUR LE MENU
    if (e.menuOpen)
    {
        e.homeMenuIsOpen = false;

        if ((e.propreX >= tailleX * 4 / 5 * tailleSprite && e.propreX <= (tailleX * 4 / 5 * tailleSprite + tailleSprite + 120)) && (e.propreY >= tailleSprite && e.propreY <= tailleSprite * 2))
        {
            e.homeInConstruction = true;
            e.menuOpen = false;
        }
        e.sourisClique = false;
        e.sourisX = NULL;
        e.sourisY = NULL;
    }

    // ACTION POUR LE MENU MAISON
    if (e.homeMenuIsOpen)
    {
        e.menuOpen = false;
        if ((e.propreX >= tailleX * 4 / 5 * tailleSprite && e.propreX <= (tailleX * 4 / 5 * tailleSprite + tailleSprite + 120)) && (e.propreY >= tailleSprite && e.propreY <= tailleSprite * 2))
        {
            e.personageInCreation = true;
            e.homeMenuIsOpen = false;
        }

        e.sourisClique = false;
        e.sourisX = NULL;
        e.sourisY = NULL;
    }

    //  TIMER DE INCIDENT
    if ((int)((clock() - clocks) / 1000) == 300)

       // if (chronTsunami.hasElapsed())
        {
            clocks = clock();
            e.incident = true;
            tsunami.activate();
            
        
       vector<int> died = tsunami.checkCollision(getPersonages());
        

        for (int i = died.size() - 1; i >= 0; --i)
        {
            cout<<"Perso "<< died[i]<<endl;
               int index = died[i];
             if (index >= 0 && index < personages.size()) {
                personages.erase(personages.begin() + index);  // Safely remove personage at index
            } 
        }
            // cout << "sfsefseffffffffffffffffffffffffffffffffffffff" << endl;
        }
   // if (chronDureeTsunami.hasElapsed())
    //{
       // e.incident = false;
       //tsunami.disactivate();
    
        
    if (chronAttackEnemies.hasElapsed())
    {
        if (enemies.empty())
            createEnemies(10);
        attackEnemies();
        if (chronDureeAttack.hasElapsed())
        {
            enemies.clear();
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

int Game::getTime()
{
    return (int)(clock() - clocks);
}

void Game::createEnemies(int numEnemies)
{

    set<Pair> uniquePairs;
    srand(time(0));

    while (uniquePairs.size() < numEnemies)
    {
        if (rand() % 2)
        { // Randomly choose between (0, y) or (x, 0)
            uniquePairs.insert({0, 1 + rand() % (tailleY - 1)});
        }
        else
        {
            uniquePairs.insert({1 + rand() % (tailleX - 1), 0});
        }
    }
    for (const auto &p : uniquePairs)
    {
        cout << "enemie cree " << p.first << " " << p.second << endl;
        Personage perso(p.first, p.second);
        perso.enemy = true;
        enemies.push_back(perso);
    }
    for (auto &enemy : enemies)
    {
        enemy.chron.defineInterval(20);
    }
}

void Game::attackEnemies()
{
    for (auto &enemy : enemies)
    {
        Personage *closestPersonage = nullptr;
        int minDistance = INT_MAX;

        for (auto &personage : personages)
        {
            if (personage.getcacheDansMaison())
            {
                continue;
            }
            int distance = abs(enemy.getX() - personage.getX()) + abs(enemy.getY() - personage.getY());

            if (distance < minDistance)
            {
                minDistance = distance;
                closestPersonage = &personage;
            }
        }

        if (closestPersonage && minDistance <= 1)
        {
            for (size_t i = 0; i < personages.size();)
            {
                if (personages[i].getX() == closestPersonage->getX() &&
                    personages[i].getY() == closestPersonage->getY() && !(personages[i].getcacheDansMaison()))
                {
                    personages.erase(personages.begin() + i);
                    break;
                }
                else
                {
                    i++;
                }
            }
        }
        else if (closestPersonage)
        {

            int dx = closestPersonage->getX() - enemy.getX();
            int dy = closestPersonage->getY() - enemy.getY();

            if (abs(dx) > abs(dy))
            {
                int newX;
                if (dx > 0)
                {
                    newX = enemy.getX() + 1; // Move right
                }
                else
                {
                    newX = enemy.getX() - 1; // Move left
                }
                if (enemy.chron.hasElapsed())
                    enemy.moveOneSquare(newX, enemy.getY());
            }
            else
            {
                int newY;
                if (dy > 0)
                {
                    newY = enemy.getY() + 1; // Move right
                }
                else
                {
                    newY = enemy.getY() - 1; // Move left
                }
                if (enemy.chron.hasElapsed())
                    enemy.moveOneSquare(enemy.getY(), newY);
            }
        }
    }
}
