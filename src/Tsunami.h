#ifndef _TSUNAMI_H
#define  _TSUNAMI_H

#include <iostream>
#include <vector>
#include "Game.h"         // Include this so you can use Game and Personage
#include "Personage.h"    


class Tsunami {
private:
    int x; // горизонтальна позиція (залишається незмінною)
    int y; // поточна вертикальна позиція
    int height; // висота поля
    bool active;

public:
    Tsunami(unsigned int startX, unsigned int givedHeight);
/* Tsunami:: Tsunami(unsigned int startX, unsigned int givedHeight) 
{
    x=startX;
    y=0;
    height= givedHeight;
    active=true;
}*/

    int getX() const;

    int getY() const;


    void update() {
        if (y < height) {
            y++;
        } else {
            active = false;
        }
    }

    bool isActive() const {
        return active;
    }


    // Перевірка чи персонаж потрапив у зону цунамі
    bool checkCollision(const Game& game, int charX, int charY) const {
        const vector<Personage>* personages = game.getPersonages();
    {
        for (unsigned int i = 0; i < personages.size(); ++i)
    {
        int xPos = personages[i].getX();
        int yPos = personages[i].getY();
        
        return (x == xPos && y == yPos);
    }
};

#endif