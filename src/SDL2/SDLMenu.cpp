#include<iostream>
#include <string>

#include "SDLMenu.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "SDLSprite.h"

using namespace std;

SDLMenu::SDLMenu()
{

}

SDLMenu::SDLMenu(SDL_Renderer* renderer, TTF_Font *f, unsigned int tS, unsigned int l, unsigned int h)
{
    //INITIALISATION DES TAILLES
    tailleSprite = tS;
    longeur = l;
    hauteur = h;

    // INREGISTRER LES IMAGES POUR LE MENU
    im_menu.loadFromFile("data/images/menu.png", renderer);
    im_home_bottom.loadFromFile("data/images/home_touche.png", renderer);
    im_home_bottom1.loadFromFile("data/images/pers_touche.png",renderer);
    //INITIALISATION DE LA TEXT 
    font = f;
}

SDLMenu::~SDLMenu()
{

}


void SDLMenu::sdlAffMenu(SDL_Renderer* renderer)
{
    SDL_Rect positionTitre;
    
    //INITIALISATION DES IMAGES DE TOUCHES
    im_menu.draw(renderer, longeur * 4 / 5 * tailleSprite, 0, longeur / 5 * tailleSprite, hauteur * tailleSprite);
    im_home_bottom.draw(renderer, longeur * 4 / 5 * tailleSprite, tailleSprite, tailleSprite, tailleSprite);
    font_color.r = 0;
    font_color.g = 0;
    font_color.b = 0;

    font_im_menu1.setSurface(TTF_RenderText_Solid(font, "Menu", font_color));
    font_im_menu1.loadFromCurrentSurface(renderer);

    positionTitre.x = longeur * 4 / 5 * tailleSprite + 2 * tailleSprite + 20;
    positionTitre.y = 0;
    positionTitre.w = 70;
    positionTitre.h = 30;

    //AFFICER LES IMAGES DU MENU SUR LA FENETRE
    SDL_RenderCopy(renderer, font_im_menu1.getTexture(), nullptr, &positionTitre);

    //AJOUTER DU TEXT
    font_im_menu2.setSurface(TTF_RenderText_Solid(font, "Construir maison", font_color));
    font_im_menu2.loadFromCurrentSurface(renderer);

    positionTitre.x = longeur * 4 / 5 * tailleSprite + tailleSprite;
    positionTitre.y = tailleSprite + 20;
    positionTitre.w = 120;
    positionTitre.h = 30;

    //AFFICER DU TEXT DE MENU DANS LA FENETRE
    SDL_RenderCopy(renderer, font_im_menu2.getTexture(), nullptr, &positionTitre);

}

void SDLMenu::sdlAffMenuMaison(SDL_Renderer* renderer)
{
    SDL_Rect positionTitre;

    //INITIALISATION DES IMAGES DE TOUCHES
    im_menu.draw(renderer, longeur * 4 / 5 * tailleSprite, 0, longeur / 5 * tailleSprite, hauteur * tailleSprite);
    im_home_bottom1.draw(renderer, longeur * 4 / 5 * tailleSprite, tailleSprite, tailleSprite, tailleSprite);
    font_color.r = 0;
    font_color.g = 0;
    font_color.b = 0;

    font_im_menu1.setSurface(TTF_RenderText_Solid(font, "Menu maison", font_color));
    font_im_menu1.loadFromCurrentSurface(renderer);

    positionTitre.x = longeur * 4 / 5 * tailleSprite + 2 * tailleSprite;
    positionTitre.y = 0;
    positionTitre.w = 110;
    positionTitre.h = 40;

    //AFFICER LES IMAGES DU MENU DANS LA FENETRE
    SDL_RenderCopy(renderer, font_im_menu1.getTexture(), nullptr, &positionTitre);

    //AJOUTER DU TEXT
    font_im_menu2.setSurface(TTF_RenderText_Solid(font, "Cree personage", font_color));
    font_im_menu2.loadFromCurrentSurface(renderer);

    positionTitre.x = longeur * 4 / 5 * tailleSprite + tailleSprite;
    positionTitre.y = tailleSprite + 25;
    positionTitre.w = 120;
    positionTitre.h = 30;

    //AFFICER DU TEXT DE MENU DANS LA FENETRE
    SDL_RenderCopy(renderer, font_im_menu2.getTexture(), nullptr, &positionTitre);
}

void SDLMenu::sdlAffScore(SDL_Renderer* renderer, unsigned int score)
{

    font_color.r = 137;
    font_color.g = 27;
    font_color.b = 27;
    string text = "Tree score: " + to_string(score);
    font_im_score.setSurface(TTF_RenderText_Solid(font, text.c_str(), font_color));
    font_im_score.loadFromCurrentSurface(renderer);

    SDL_Rect positionTitre;
    positionTitre.x = (longeur - 4) * tailleSprite;
    positionTitre.y = 0;
    positionTitre.w = 120;
    positionTitre.h = 30;

    //AFFICER LA SCORE DANS LA FENETRE
    SDL_RenderCopy(renderer, font_im_score.getTexture(), nullptr, &positionTitre);
}
