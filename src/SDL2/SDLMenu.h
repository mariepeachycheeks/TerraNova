#ifndef _SDLMENU_H
#define _SDLMENU_H

#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "SDLSprite.h"


class SDLMenu
{
private:
    unsigned int tailleSprite, longeur, hauteur;

    TTF_Font *font;

    SDLSprite font_im_score_bois;
    SDLSprite font_im_score_ble;
    SDLSprite font_im_menu1;
    SDLSprite font_im_menu2;
    SDLSprite font_im_menu3;
    SDLSprite font_im_menu4;
    SDLSprite font_im_temp;
    //SDLSprite font_im_temp_ataque;

    SDL_Color font_color;
    SDL_Color font_color_bois;
    SDL_Color font_color_ble;
    SDL_Color font_color_remp_critique;

    SDLSprite im_menu;
    SDLSprite im_home_bottom;
    SDLSprite im_home_bottom1;
    SDLSprite im_score_bois;
    SDLSprite im_score_ble;

    SDL_Rect positionTitre_menu;
    SDL_Rect positionTitre_touch;
    SDL_Rect positionTitre_menu_maison;
    SDL_Rect positionTitre_bois;
    SDL_Rect positionTitre_ble;
    SDL_Rect positionTitre_temp;
    //SDL_Rect positionTitre_temp_eneemies;

public:
    /*Construcreur par defaut*/
    SDLMenu();

    /*Constructeur qui prend en parametres un pointeur sur renderer et les tailles de case, longeur et hauteaur du terrain 
    et charge des images à partir d'un fichier dans les variables de class SDLSprite*/ 
    SDLMenu(SDL_Renderer * renderer, TTF_Font *f, unsigned int tS, unsigned int l, unsigned int h);
   
    /*Destructeur - destruct les textures et des surphases*/
    ~SDLMenu();

    /*procedure sdlAffMenu [lien sur renderer] - affiche le menu dans la fenetre*/
    void sdlAffMenu(SDL_Renderer* renderer);

    /*procedure sdlAffMenuMaison [lien sur renderer] - affiche le menu de la maison dans la fenetre*/
    void sdlAffMenuMaison(SDL_Renderer* renderer);

    /*procedure sdlAffScore  [lien sur renderer , entier positive , entier positive] - affiche le score de bois et de nuris dans le fenetre*/
    void sdlAffScore(SDL_Renderer* renderer, unsigned int score, unsigned int score2, int t);
};

#endif