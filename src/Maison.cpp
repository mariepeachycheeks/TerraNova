#include <iostream>
#include "Maison.h"

using namespace std;

Maison::Maison(int x, int y)
{
    mx = x;
    my = y;
    score = 100;
    max_people = 5;
    current_people = 0;
}

Maison &Maison::getMaison()
{
    return *this;
}

int Maison::getMX() const
{

    return this->mx;
}
int Maison::getMY() const
{

    return this->my;
}

void Maison::personageEnter(unsigned int people)
{

    while (current_people < max_people && people > 0)
    {
        current_people++;
        people--;
    }
    cout << "there are " << current_people << " at home" << endl;
    if (people > 0)
    {
        cout << "There ere no more space " << people << " people must stay outside." << endl;
    }
}

void Maison::personageExit(unsigned int people)
{

    if (people >= current_people)
    {
        current_people = 0;
    }
    else
    {
        current_people -= people;
    }
    cout << "there are " << current_people << " people in the house" << endl;
}

bool Maison::isInside(Personage p)
{

    int posX_personage = p.getX();
    int posY_personage = p.getY();

    if ((getMX() == posX_personage && getMY() == posX_personage) ||
        (getMX() + 1 == posX_personage && getMY() == posX_personage) ||
        (getMX() == posX_personage && getMY() + 1 == posX_personage) ||
        (getMX() + 1 == posX_personage && getMY() + 1 == posX_personage)

    )
    {
        cout << "personage is inside" << endl;
        return true;
    }

    else
    {
        cout << "personage is not at home" << endl;
        return false;
    }
}

unsigned int Maison::damage(unsigned int damage)
{
    if (damage > score)
        score = 0;
    else
        score -= damage;

    cout << "score of the house " << score << endl;
    return score;
}

unsigned int Maison::getScore() const
{
    return this->score;
}
