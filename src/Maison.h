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
<<<<<<< HEAD
vector<unsigned int> Person;
=======
    vector<unsigned int> Person;
>>>>>>> 2b23c04c81eb4036340e0ec9cdc80e77bca244c9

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

    // void destroy();
};

#endif
