#ifndef EVENT_H
#define EVENT_H

#include <iostream>

class Event
{
public:
    bool fermer;
    bool sourisClique;
    bool clavierClique;
    bool menuOpen;
    bool homeInConstruction;
    bool homeMenuIsOpen;
    bool personageInCreation;
    char derniereTouche;
    int sourisX, sourisY, propreX, propreY;

    Event();
    void renouveller();
};

#endif