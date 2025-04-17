#ifndef _SDL_SPRITE_H
#define _SDL_SPRITE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

class SDLSprite
{

    private: 
    SDL_Surface *m_surface;
    SDL_Texture *m_texture;
    bool m_hasChanged;

    public:

    SDLSprite();
    ~SDLSprite();

    //constructeur en mode recopie
    SDLSprite(const SDLSprite &im);

    //operator = pour comparer les images
    SDLSprite &operator=(const SDLSprite &im);

    //Ajout l'image d'un fichier
    void loadFromFile(const char *filename, SDL_Renderer *renderer);
    
    //Ajout l'image d'un autre image
    void loadFromCurrentSurface(SDL_Renderer *renderer);
    
    //ajouter le texture dans renderer 
    void draw(SDL_Renderer *renderer, int x, int y, int w = -1, int h = -1);
    
    //change le surphese
    void setSurface(SDL_Surface *s);

    SDL_Texture* getTexture()const;

    //liberation de la memoir
    void free();
};

#endif