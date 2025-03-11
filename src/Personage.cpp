#include <iostream>
#include "Personage.h"
#include <windows.h>

using namespace std;

Personage::Personage()
{
    // changer au milieu de la terrain
    m_x = m_y = 1;
}

Personage::Personage(int x, int y)
{
    // changer au milieu de la terrain
    m_x = x;
    m_y = y;
}

void Personage::move(int posX, int posY)
{
    int X, Y;
    X = m_x;
    Y = m_y;
    while (X < posX)
    {
        moveOneSquare(X + 1, Y);
    };
    while (X > posX)
    {
        moveOneSquare(X - 1, Y);
    };
    while (Y < posY)
    {
        moveOneSquare(X, Y + 1);
    };
    while (Y > posY)
    {
        moveOneSquare(X, Y - 1);
    };
}

void Personage::moveOneSquare(int posX, int posY)
{
    Sleep(2);
    m_x = posX;
    m_y = posY;
}
