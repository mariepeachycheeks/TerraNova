#ifndef _GAME_H
#define _GAME_H

#include "Terrain.h"
#include "Personage.h"
#include "Events.h"
#include "Maison.h"
#include "Tsunami.h"
#include "Chronolog.h"

#include <vector>
#include <time.h>

using namespace std;
typedef pair<int, int> Pair;
class Game
{

private:
    vector<Personage> personages;
    vector<Personage> enemies;
    Terrain terrain;
    Tsunami tsunami; // nulyovii constructor
    unsigned int tailleSprite;
    unsigned int tailleX;
    unsigned int tailleY;
    clock_t clocks;
    vector<Maison> maisons;
    Chronolog chronTsunami, chronDureeTsunami, chronAttackEnemies, chronDureeAttack;
    void createEnemies(int numEnemies);
    bool victory = false;
    bool attack = false;

public:
    void gameAfficherTerrain() const;
    Game(unsigned int terrainWidth, unsigned int terrainHeight, unsigned int tS);
    // void moveOnePersonage(unsigned int positionPersonnage, int xFin, int yFin);
    // vector<Pair> findWayA(int xStart, int yStart, int xFin, int yFin);
    // void move(unsigned int positionPersonnage, int xFin, int yFin);
    void addPersonage(const Personage &p);
    Personage *getPersonage(unsigned int posPersonage);
    Personage *getPersonage(int xPos, int yPos);
    Personage *getEnemi(int xPos, int yPos);
    Terrain *getTerrain();
    Tsunami *getTsunami();
    void update(Event &e);
    // void updateTerrain(Event ev, const Personage p);
    unsigned int getXTerrain();
    unsigned int getYTerrain();
    unsigned int quantitePersonages();
    unsigned int quantiteEnemis();
    Personage *getEnemies(unsigned int posEnemies);
    bool retrouverMaison(int x, int y);
    const vector<Personage> *getPersonages() const
    {
        return &personages;
    }
    void addMaison(const Maison &m);
    const vector<Maison> *getMaison() const;
    void attackEnemies();
    vector<Personage> *getEnemies();
    int getTime();

    bool getMaisonDistructed(unsigned int x , unsigned int y);
    //  void startGame();
};

#endif
