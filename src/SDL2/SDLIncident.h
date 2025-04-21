#ifndef _SDLINCIDENT_H
#define _SDLINCIDENT_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "SDLSprite.h"

#define HOUTEUR_TERRAIN 20
#define LONGEUR_TERRAIN 40

class SDLIncident
{
private:
    unsigned int tailleSprite, longeur, hauteur;
    SDLSprite im_vague;
    SDLSprite im_vague1;
    SDLSprite im_vague2;
    SDLSprite font_text_incident;

    TTF_Font *font;

    SDL_Color font_color;
    
    SDL_Rect positionTitre;
public:
    /*Construcreur par defaut*/
    SDLIncident();

    /*Constructeur qui prend en parametres un pointeur sur renderer et les tailles de case, longeur et hauteaur du terrain 
    et charge des images à partir d'un fichier dans les variables de class SDLSprite*/ 
    SDLIncident(SDL_Renderer * renderer,TTF_Font *f, unsigned int tS, unsigned int l, unsigned int h);
   
    /*Destructeur*/
    ~SDLIncident();

    /*procedure sdlAffTsunami [lien sur renderer] - affiche le tsunami dans le fenetre*/
    void sdlAffTsunami(SDL_Renderer * renderer, int pointAffichageX);

};

#endif