#ifndef _SDL_MESSAGE_H
#define _SDL_MESSAGE_H

#include <time.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "SDLSprite.h"
#include "../Events.h"

class SDLMessage
{
private:
    
    int tailleSprite, longeur, hauteur;
    TTF_Font *font;

    SDL_Color text_color;

    std::string case_non_valid;
    std::string err_no_wood;
    std::string err_no_food;

    SDLSprite font_case_non_valid;
    SDLSprite font_err_no_wood;
    SDLSprite font_err_no_food;

    
    SDL_Rect positionTitre;

    clock_t timer;

public:
    /*Construcreur par defaut - qui charge les styles de texte, initialise les posinion de texte sur la fenetre*/
    SDLMessage(SDL_Renderer *renderer, TTF_Font *f, unsigned int x , unsigned int y ,unsigned int ts);

    /*Destructeur - vider les sprites */
    ~SDLMessage();
    /*affMessages [renderer , event] - afficher des messages si les bollen lies sont en true*/
    void affMessages(SDL_Renderer *renderer, Event &e);
};

#endif