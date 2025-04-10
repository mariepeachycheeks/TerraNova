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
    bool incident;

    char derniereTouche;
    int sourisX, sourisY, propreX, propreY;

    /*Constructeur - metr tout booleen en false et les autre variable en NULL*/
    Event();

    /*procedure renouveller [] - metr tout booleen en false et les autre variable en NULL*/
    void renouveller();

    /*procedure destructionEventPourBoucle [] - metr certain booleen en false et variable en NULL */
    void destructionEventPourBoucle();
};

#endif