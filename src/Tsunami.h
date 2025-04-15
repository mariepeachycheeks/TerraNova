#ifndef _TSUNAMI_H
#define  _TSUNAMI_H

#include <iostream>
#include <vector>
      
#include "Personage.h"    
using namespace std;

class Tsunami {
private:
    int x; // горизонтальна позиція (залишається незмінною)
    int y; // поточна вертикальна позиція
   // int height; // висота поля
    bool active;

public:
    Tsunami();
    Tsunami(unsigned int startX, unsigned int startY);

    int getX() const;

    int getY() const;

   // void update();

    bool isActive() const;

    void activate();

    void disactivate();

 vector<int> checkCollision(const vector<Personage>* personages);
};

#endif