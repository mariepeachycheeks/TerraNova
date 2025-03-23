#include <iostream>
#include "SDLJeu.h"
#include "SDLEvent.h"
#include "../Terrain.h"
#include "../Personage.h"
#include "SDLSprite.h"
#include "../Case.h"

using namespace std;

int main(int argc, char **argv)
{
    unsigned int sprite = 55;
    SDLEvent e;
    Personage per(15,5);
    Terrain ter(35,15);
    SDLJeu sj(ter,sprite);
    
    
    while (!e.fermeture())
    {
        sj.sdlAff(ter,per);
        SDL_Delay(16); // ~60 FPS
        if(e.touchSuri())
        {
            int x,y;
            e.touchSuri(x,y);
            x = (int) x / sprite;
            y = (int) y / sprite;
            per.move(x,y);
        }
    }

    return 0;
}