#ifndef _PERSONAGE_H
#define _PERSONAGE_H

#include <vector>

using namespace std;

class Personage
{
private:
    int m_x, m_y;
    void moveOneSquare(int posX, int posY);
    vector<pair<int, int> > findWay(int xFin, int yFin); // Function declaration

public:
    Personage();
    Personage(int x, int y);
    int getX() const;
    int getY() const;
    void move(int posX, int posY); // Method to move the personage
};

inline int Personage::getX() const { return m_x; }
inline int Personage::getY() const { return m_y; }

#endif
