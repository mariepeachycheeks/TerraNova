#include <iostream>
#include "Personage.h"
#include <unistd.h>

using namespace std;

Personage::Personage()
{
    m_x = m_y = 1; // Default starting position (1, 1)
}

Personage::Personage(int x, int y)
{
    m_x = x;
    m_y = y;
    // debug cout
    cout << "Personnage positionné " << m_x << "  " << m_y << endl;
}

vector<pair<int, int> > Personage::findWay(int xFin, int yFin)
{
    vector<pair<int, int> > path;

    int currX = m_x, currY = m_y; // Starting position

    // Move horizontally first
    while (currX != xFin)
    {
        currX += (xFin > currX) ? 1 : -1;
        path.push_back( make_pair(currX, currY) );
    }

    // Move vertically next
    while (currY != yFin)
    {
        currY += (yFin > currY) ? 1 : -1;
        path.push_back( make_pair(currX, currY) );
    }

    return path;
}

void Personage::move(int xFin, int yFin)
{
    vector<pair<int, int> > path = findWay(xFin, yFin);

    // cout pour debugger
    cout << "Path: ";
    for (int i = 0; i < path.size(); i++)
    {
        cout << "(" << path[i].first << ", " << path[i].second << ") ";
    }

    cout << endl;
    while (!path.empty())
    {
        pair<int, int> currentPair = path.front();
        moveOneSquare(currentPair.first, currentPair.second);
        // cout pour debbuger
        cout << "(" << currentPair.first << ", " << currentPair.second << ") ";
        path.erase(path.begin());
    }
}

void Personage::moveOneSquare(int posX, int posY)
{
    sleep(20);
    m_x = posX;
    m_y = posY;
    cout << "Moved to: (" << m_x << ", " << m_y << ")" << endl;
}
