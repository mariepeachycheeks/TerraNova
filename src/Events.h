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
    char derniereTouche;
    int sourisX, sourisY, propreX, propreY;

    Event();
};

#endif