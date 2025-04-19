#ifndef _PERSONAGE_H
#define _PERSONAGE_H

#include <vector>
#include "Events.h"
#include <SDL2/SDL.h>
#include "Chronolog.h"

class Maison;
class Terrain;
using namespace std;
typedef pair<int, int> Pair;

class Personage
{
private:
    int m_x, m_y;
    int moveToX = 0;
    int moveToY = 0;
    int indexEnemyToKill;
    vector<Pair> findWay(int xFin, int yFin); // Function declaration
    bool cacheDansMaison;
    bool busyCutingTree = false;
    bool busyCutingMais = false;

    bool killingEnemy = false;
    Chronolog chronCut;

public:
    bool enemyAlive;
    Chronolog chron;
    bool chosen;
    bool movePersonnage;
    vector<Pair> pathPersonage;
    bool enemy = false;
    int indexPathPersonage = 0;
    Personage();
    Personage(int x, int y);
    int getX() const;
    int getY() const;
    // void move(int posX, int posY, vector<Pair> path, Chronolog chron); // Method to move the personage
    void moveOneSquare(int posX, int posY);
    void updatePersonage(Event e, const vector<Maison> *maisons, Terrain *terre);
    void getPersonage(int x, int y);
    bool getcacheDansMaison() const;
    void setcacheDansMaison(bool val);
    void setBusyCutingMais(bool val);
    void setBusyCutingTree(bool val);
    bool getBusyCutingMais();
    bool getBusyCutingTree();
    static vector<Pair> findWayA(int xStart, int yStart, int xFin, int yFin, const Terrain *t, bool enemy);
    void killPersonage(Personage *closestPersonage);

    // bool getBusyCuting();
    //  void moveNew(const Game *t);
};

inline int Personage::getX() const { return m_x; }
inline int Personage::getY() const { return m_y; }

#endif
