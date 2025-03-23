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

    public:

        Maison(unsigned int x, unsigned int y);

        int getMX()const;

        int getMY()const;

        unsigned int getScore()const;

        Maison& getMaison();

        void personageEnter(unsigned int people);

        void personageExit(unsigned int people);

        bool isInside(Personage p);

        unsigned int damage(unsigned int damage);

        //void destroy();


    
};



#endif
