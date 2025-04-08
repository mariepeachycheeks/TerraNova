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
#include "../Case.h"

#define HOUTEUR_TERRAIN 20
#define LONGEUR_TERRAIN 40

class SDLJeu
{
private:
    unsigned int tailleSprite, longeur, hauteur;
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    TTF_Font *font;

    SDLSprite font_im;
    SDLSprite font_im_menu1;
    SDLSprite font_im_menu2;
    SDL_Color font_color;

    Mix_Chunk *sound;
    bool withSound;

    SDLSprite im_grass;
    SDLSprite im_ocean;
    SDLSprite im_forret;
    SDLSprite im_personage;
    SDLSprite im_maison;

    SDLSprite im_menu;
    SDLSprite im_home_bottom;

    bool souris;
    bool touche;

public:
    SDLJeu(unsigned int x, unsigned int y, unsigned int tS);
    ~SDLJeu();
    // bool sdlFermeture();
    void sdlAff(Terrain * ter, Game game, Event e);
    void sdlAffPersonage(Personage per);
    void sdlAffMenu();
    void sdlAffMenuMaison();
    SDL_Renderer *getRenderer() const;
    void boucle();
    bool retrouverMaison(Game g, int x ,int y);
};

#endif