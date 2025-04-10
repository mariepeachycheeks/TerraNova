#ifndef _PERSONAGE_H
#define _PERSONAGE_H

#include <vector>
#include "Events.h"

#include <SDL2/SDL.h>
#include "Chronolog.h"
class Maison;
using namespace std;
typedef pair<int, int> Pair;

class Personage
{
private:
    int m_x, m_y;

    vector<Pair> findWay(int xFin, int yFin); // Function declaration
    bool cacheDansMaison;

public:
    Chronolog chron;
    bool chosen;
    bool movePersonnage;
    vector<Pair> pathPersonage;
    int indexPathPersonage = 0;
    Personage();
    Personage(int x, int y);
    int getX() const;
    int getY() const;
    // void move(int posX, int posY, vector<Pair> path, Chronolog chron); // Method to move the personage
    void moveOneSquare(int posX, int posY);
    void updatePersonage(Event e, const vector<Maison> *maisons);
    void getPersonage(int x, int y);
    bool getcacheDansMaison() const;
    void setcacheDansMaison(bool val);
    // void moveNew(const Game *t);
};

inline int Personage::getX() const { return m_x; }
inline int Personage::getY() const { return m_y; }

#endif
