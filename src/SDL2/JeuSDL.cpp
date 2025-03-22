#include <iostream>
#include "SDLJeu.h"

using namespace std;

int main(int argc, char **argv)
{
    SDLJeu sj;

    // Головний цикл
    while (!sj.sdlFermeture())
    {
        sj.sdlAff();
        SDL_Delay(16); // ~60 FPS
    }

    return 0;
}