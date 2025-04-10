#include <iostream>

#include "SDLIncident.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "SDLSprite.h"

using namespace std;

SDLIncident::SDLIncident()
{

}

SDLIncident::SDLIncident(SDL_Renderer * renderer,TTF_Font *f, unsigned int tS, unsigned int l, unsigned int h)
{   
    //INITIALISATION DES TAILLES
    tailleSprite = tS;
    longeur = l;
    hauteur = h;

    // INREGISTRER LES IMAGES POUR LE MENU
    im_vague.loadFromFile("data/images/vague.png", renderer);

    font = f;
}
SDLIncident::~SDLIncident()
{

}

void SDLIncident::sdlAffTsunami(SDL_Renderer * renderer, int pointAffichageX)
{
    SDL_Rect positionTitre;
    //INITIALISATION COULEUR DU TEXT
    font_color.r = 228;
    font_color.g = 23;
    font_color.b = 23;
    //AJOUTER DU TEXT
    font_text_incident.setSurface(TTF_RenderText_Solid(font, "TSUNAMI", font_color));
    font_text_incident.loadFromCurrentSurface(renderer);

    positionTitre.x = longeur * 2 / 5 * tailleSprite;
    positionTitre.y = tailleSprite + 20;
    positionTitre.w = 250;
    positionTitre.h = 50;



    //AFFICHAGE DE TSUNAMI DANS LE FENETRE
    im_vague.draw(renderer,  pointAffichageX * tailleSprite ,  0 , tailleSprite*2, hauteur*tailleSprite);  
    //AFFICER DU TEXT DE MENU DANS LA FENETRE
    SDL_RenderCopy(renderer, font_text_incident.getTexture(), nullptr, &positionTitre);
    SDL_RenderPresent(renderer);
}