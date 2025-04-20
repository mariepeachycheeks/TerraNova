#ifndef _SDLJEU_H
#define _SDLJEU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "../Terrain.h"
#include "../Personage.h"
#include "../Game.h"
#include "SDLSprite.h"
#include "SDLMenu.h"
#include "SDLIncident.h"
#include "../Case.h"
#include "SDLAnimation.h"
#include "SDLMenuJeu.h"
#include "SDLMessage.h"

#define HOUTEUR_TERRAIN 20
#define LONGEUR_TERRAIN 40

class SDLJeu
{
private:
    unsigned int tailleSprite, longeur, hauteur;
    bool fin = false;
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;
    Event ev;

    TTF_Font *font;

    SDLSprite font_im;
    SDLSprite font_im_menu1;
    SDLSprite font_im_menu2;
    SDL_Color font_color;

    Mix_Chunk *sound;
    Mix_Chunk *sound_perdu;
    Mix_Chunk *sound_gagne; 
    bool withSound;

    SDLSprite im_grass;
    SDLSprite im_ocean;
    SDLSprite im_forret;
    SDLSprite im_personage;
    SDLSprite im_personage_caher;
    SDLSprite im_maison;
    SDLSprite im_ble;
    SDLSprite im_enemie;
    SDLSprite im_maison_distructed;
    SDLSprite im_personage_in_distructed_maison;
    SDLSprite im_victior;
    SDLSprite im_perdre;

    SDLMenu *menu;

    SDLIncident *incidant;

    SDLAnimation *anim;

    SDLMenuJeu *menu_prencipal;

    SDLMessage *message;

public:
    SDLJeu(unsigned int x, unsigned int y, unsigned int tS);
    ~SDLJeu();
    // bool sdlFermeture();
    void sdlAff(Terrain * ter, Game game);
    SDL_Renderer *getRenderer() const;
    void boucle(Game game);
    void Afftsunami(Terrain * ter, Game game);
    void affMenuPrencipal();
    void affGagnerPerdre();
};

#endif