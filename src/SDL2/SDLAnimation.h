#ifndef _SDL_ANIMATION_H
#define _SDL_ANIMATION_H


#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "SDLSprite.h"

class SDLAnimation
{
private:
    unsigned int tailleSprite; 
    SDLSprite im_animcouper1;
    SDLSprite im_animcouper2;
    SDLSprite im_animcouper3;
    SDLSprite im_animcouper4;
    SDLSprite im_animcouper5;

public:
    SDLAnimation(SDL_Renderer * renderer, unsigned int ts);
    void affAnimationCouper(SDL_Renderer *renderer, unsigned int x, unsigned int y);
};


#endif