#ifndef _SDLMENU_JEU_H
#define _SDLMENU_JEU_H

#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include "SDLSprite.h"


class SDLMenuJeu
{
private:
    int tailleSprite, longeur, hauteur;

    TTF_Font *font_name;
    TTF_Font *font_basique;

    SDLSprite im_background;
    SDLSprite im_background2;

    SDL_Color text_color;
    SDL_Color text_color_regles;

    std::string name_jeu;
    std::string regle_de_jeu;
    std::string touche_play;
    std::string touche_regles;
    std::string touche_sortir;
    std::string touche_retour;
    std::string creators;

    SDLSprite font_name_jeu;
    SDLSprite font_regle_de_jeu;
    SDLSprite font_touche_play;
    SDLSprite font_touche_regles;
    SDLSprite font_touche_sortir;
    SDLSprite font_touche_retour;
    SDLSprite font_creators;
    
    SDL_Rect positionTitre_name_jeu;
    SDL_Rect positionTitre_regle_de_jeu;
    SDL_Rect positionTitre_touche_play;
    SDL_Rect positionTitre_touche_regles;
    SDL_Rect positionTitre_touche_sortir;
    SDL_Rect positionTitre_touche_retour;
    SDL_Rect positionTitre_creators;

    SDL_Event event;

    Mix_Chunk *sound;

    bool finDeMenu;
    bool menuRegles;

public:
    /*Construcreur par defaut - qui charge des imeges, les styles de texte, le text de regles d`au fichier
    et le texte des touches, initialise les posinion de texte sur la fenetre*/
    SDLMenuJeu(SDL_Renderer *renderer, unsigned int x , unsigned int y ,unsigned int ts);

    /*Destructeur - etendre la musique */
    ~SDLMenuJeu();

    /*affMenuPrencipal [renderer] - ajout l`affichage de la menu dans renderer*/
    void affMenuPrencipal(SDL_Renderer *renderer);

    /*affMenuRegles [renderer ] - ajout l`affichage de la menu des regles dans renderer*/
    void affMenuRegles(SDL_Renderer *renderer);

    /*boucleMenuPrencipal [renderer] - affiche le menu sur la fenetre*/
    void boucleMenuPrencipal(SDL_Renderer *renderer, bool &exit);
};

#endif