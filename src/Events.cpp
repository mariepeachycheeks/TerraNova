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
    derniereTouche = 0;
    sourisX = 0;
    sourisY = 0;
    propreX = 0;
    propreY = 0;
}

