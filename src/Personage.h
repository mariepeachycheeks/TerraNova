#ifndef _PERSONAGE_H
#define _PERSONAGE_H

#include "Terrain.h"

class Personnage
{
private:
    int m_x, m_y;
    void move(int posx, int posy);
    void moveOneSquare(int posx, int posy);

public:
    Personnage();
    Personnage(int x, int y);
    int getX() const;
    int getY() const;
};

inline int Personnage::getX() const { return m_x; }

inline int Personnage::getY() const { return m_y; }

#endif
