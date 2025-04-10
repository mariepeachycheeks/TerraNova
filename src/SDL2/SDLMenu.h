#ifndef _SDLMENU_H
#define _SDLMENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "SDLSprite.h"

#define HOUTEUR_TERRAIN 20
#define LONGEUR_TERRAIN 40

class SDLMenu
{
private:
    unsigned int tailleSprite, longeur, hauteur;

    TTF_Font *font;

    SDLSprite font_im_score;
    SDLSprite font_im_menu1;
    SDLSprite font_im_menu2;

    SDL_Color font_color;

    SDLSprite im_menu;
    SDLSprite im_home_bottom;
    SDLSprite im_home_bottom1;

public:
    /*Construcreur par defaut*/
    SDLMenu();

    /*Constructeur qui prend en parametres un pointeur sur renderer et les tailles de case, longeur et hauteaur du terrain 
    et charge des images à partir d'un fichier dans les variables de class SDLSprite*/ 
    SDLMenu(SDL_Renderer * renderer, TTF_Font *f, unsigned int tS, unsigned int l, unsigned int h);
   
    /*Destructeur*/
    ~SDLMenu();

    /*procedure sdlAffMenu [lien sur renderer] - affiche le menu dans la fenetre*/
    void sdlAffMenu(SDL_Renderer* renderer);

    /*procedure sdlAffMenuMaison [lien sur renderer] - affiche le menu de la maison dans la fenetre*/
    void sdlAffMenuMaison(SDL_Renderer* renderer);

    /*procedure sdlAffScore  [lien sur renderer , entier positive] - affiche le score de bois dans le fenetre*/
    void sdlAffScore(SDL_Renderer* renderer, unsigned int score);
};

#endif