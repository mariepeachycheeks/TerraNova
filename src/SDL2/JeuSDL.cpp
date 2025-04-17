#include <iostream>
#include "SDLJeu.h"
#include "../Terrain.h"
#include "../Personage.h"
#include "SDLSprite.h"
#include "../Case.h"
#include "../Game.h"

using namespace std;

const unsigned int LONGEUR = 30;
const unsigned int HAUTEUR = 15;

int main(int argc, char **argv)
{
    Game game(LONGEUR, HAUTEUR, 50);
    SDLJeu sj(LONGEUR, HAUTEUR, 50);
    sj.boucle(game);

    /*unsigned int sprite = 45;
   MySDLEvent e(sprite);
   Game game(35, 15);
  Personage per(15, 5);
   game.addPersonage(per);
   Terrain ter = *game.getTerrain();
   SDLJeu sj(ter, sprite);
   SDL_Renderer *renderer = sj.getRenderer();
   while (!e.fermeture())
   {
       sj.sdlAff(ter, per);
       SDL_Delay(16); // ~60 FPS
   }
*/
    return 0;
}