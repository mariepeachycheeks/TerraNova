#ifndef EVENT_H
#define EVENT_H

#include <iostream>

class Event
{
public:
    bool fermer;
    bool sourisClique;
    bool clavierClique;
    char derniereTouche;
    int sourisX, sourisY;

    Event();
};

#endif