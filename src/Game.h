#ifndef _GAME_H
#define _GAME_H

#include "Terrain.h"
#include "Personage.h"
#include "Events.h"
#include "Maison.h"
#include <vector>

using namespace std;
typedef pair<int, int> Pair;
class Game
{

private:
    vector<Personage> personages;
    vector<Maison> maisons;
    Terrain terrain;

public:
    void gameAfficherTerrain() const;
    Game(unsigned int terrainWidth, unsigned int terrainHeight);
    void addPersonage(const Personage &p);
    Personage *getPersonage(unsigned int posPersonage);
    Personage *getPersonage(int xPos, int yPos);
    Terrain *getTerrain();
    void update(Event& e);
    // void updateTerrain(Event ev, const Personage p);
    unsigned int getXTerrain();
    unsigned int getYTerrain();
    unsigned int quantitePersonages();
    const vector<Personage> *getPersonages() const
    {
        return &personages;
    }
    void addMaison(const Maison &m);
    //  void startGame();
};

#endif
