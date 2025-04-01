#ifndef _PERSONAGE_H
#define _PERSONAGE_H

#include <vector>
#include "Events.h"

#include <SDL2/SDL.h>
#include "Chronolog.h"
using namespace std;
typedef pair<int, int> Pair;

class Personage
{
private:
    int m_x, m_y;

    vector<Pair> findWay(int xFin, int yFin); // Function declaration

public:
    // Chronolog chrono;
    bool chosen;
    Personage();
    Personage(int x, int y);
    int getX() const;
    int getY() const;
    void move(int posX, int posY); // Method to move the personage
    void moveOneSquare(int posX, int posY);
    void updatePersonage(Event e);
    void getPersonage(int x, int y);
    // void moveNew(const Game *t);
};

inline int Personage::getX() const { return m_x; }
inline int Personage::getY() const { return m_y; }

#endif
