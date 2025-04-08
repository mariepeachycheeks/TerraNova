#include <iostream>
#include "Events.h"

using namespace std;

Event::Event()
{
    fermer = false;
    sourisClique = false;
    clavierClique = false;
    menuOpen = false;
    homeInConstruction = false;
    homeMenuIsOpen = false;
    personageInCreation = false;
    derniereTouche = 0;
    sourisX = 0;
    sourisY = 0;
    propreX = 0;
    propreY = 0;
}

void Event::renouveller()
{
    fermer = false;
    sourisClique = false;
    clavierClique = false;
    menuOpen = false;
    homeInConstruction = false;
    homeMenuIsOpen = false;
    personageInCreation = false;
    derniereTouche = 0;
    sourisX = 0;
    sourisY = 0;
    propreX = 0;
    propreY = 0;  
}

