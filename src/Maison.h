#ifndef _Maison_H
#define _Maison_H

#include "Case.h"
#include "Personage.h"
#include <vector>
using namespace std;

class Maison
{

private:
    unsigned int mx, my;
    unsigned int score;
    unsigned int max_people;
    unsigned int current_people;
    vector<unsigned int> Person;
    bool destroyed ;

public:
    Maison(int x, int y);

    int getMX() const;

    int getMY() const;

    unsigned int getScore() const;

    Maison &getMaison();

    void personageEnter(unsigned int people);

    void personageExit(unsigned int people);

    
    bool isInside(int posX_personage, int posY_personage) const;

    unsigned int damage(unsigned int damage);

    void addPersonage(unsigned int i);

    bool getDistroyed();
    // void destroy();
};

#endif
