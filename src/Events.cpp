#include <iostream>
#include "Events.h"

using namespace std;

Event::Event()
{
    fermer = false;
    sourisClique = false;
    clavierClique = false;
    derniereTouche = 0;
    sourisX = 0;
    sourisY = 0;
}
