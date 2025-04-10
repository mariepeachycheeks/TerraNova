#include <iostream>
#include "Terrain.h"
#include "Personage.h"
#include "Case.h"
#include "Maison.h"
#include "Events.h"
#include <vector>
#include <math.h>
// #include "winTxt.h"
// #include "txtJeu.h"


using namespace std;


Tsunami::Tsunami(unsigned int startX, unsigned int givedHeight) {
    x = startX;
    y = 0;
    height = givedHeight;
    active = true;
}

int Tsunami::getX() const {
    return x;
}

int Tsunami::getY() const {
    return y;
}

void Tsunami::update() {
    if (y < height) {
        y++;
    } else {
        active = false;
    }
}

bool Tsunami::isActive() const {
        return active;
    }



vector<int> Tsunami::checkCollision(const vector<Personage> * personages) const {
  
    vector<int> died; 

    if (!personages) return false;

    for (size_t i = 0; i < personages->size(); ++i) {
        int xPos = personages->at(i).getX();
        int yPos = personages->at(i).getY();

        // Collision logic: tsunami hits current vertical line (x) and height (y)
        if (xPos == x && yPos == y  && !personages->at(i).getcacheDansMaison() ) {
             died.push_back(i);
        }
    }

    return died;
}