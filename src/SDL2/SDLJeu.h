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
    SDL_Color font_color;

    Mix_Chunk *sound;
    bool withSound;

    SDLSprite im_grass;
    SDLSprite im_ocean;
    SDLSprite im_forret;
    SDLSprite im_personage;
    SDLSprite im_maison;

    bool souris;
    bool touche;

public:
    SDLJeu(unsigned int x, unsigned int y, unsigned int tS);
    ~SDLJeu();
    // bool sdlFermeture();
    void sdlAff(Terrain * ter, Game game);
    void sdlAffPersonage(Personage per);
    SDL_Renderer *getRenderer() const;
    void boucle();
};

#endif