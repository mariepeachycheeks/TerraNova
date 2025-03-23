#ifndef _PERSONAGE_H
#define _PERSONAGE_H

#include <vector>

using namespace std;
typedef pair<int, int> Pair;

class Personage
{
private:
    int m_x, m_y;
    bool chosen;
    vector<Pair> findWay(int xFin, int yFin); // Function declaration

public:
    Personage();
    Personage(int x, int y);
    int getX() const;
    int getY() const;
    void move(int posX, int posY); // Method to move the personage
    void moveOneSquare(int posX, int posY);
    void updatePersonage(int x, int y);
    // void moveNew(const Game *t);
};

inline int Personage::getX() const { return m_x; }
inline int Personage::getY() const { return m_y; }

#endif
