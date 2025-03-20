#include <cassert>
#include <time.h>
#include <stdlib.h>
#include <iostream>
#include "SDLJeu.h"


using namespace std;



float temps()
{
    return float(SDL_GetTicks()) / CLOCKS_PER_SEC; // conversion des ms en secondes en divisant par 1000
}
// ============= CLASS SDLJEU =============== //

SDLJeu::SDLJeu() 
{
    
    // Initialisation de la SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        cout << "Erreur lors de l'initialisation de la SDL : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
    if (TTF_Init() != 0)
    {
        cout << "Erreur lors de l'initialisation de la SDL_ttf : " << TTF_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    
    if (!(IMG_Init(imgFlags) & imgFlags))
    {
        cout << "SDL_image could not initialize! SDL_image Error: " << IMG_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
   
        withSound = true;
    int dimx, dimy;
    dimx = ter.getDimX(); //treba tut vivesty dimentionu terra---------------------------------------------------------------------------------------
    dimy = ter.getDimY();
    dimx = dimx * TAILLE_SPRITE;
    dimy = dimy * TAILLE_SPRITE;
    // Creation de la fenetre
    window = SDL_CreateWindow("Terra", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, dimx, dimy, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window == nullptr)
    {
        cout << "Erreur lors de la creation de la fenetre : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // IMAGES
    im_personage.loadFromFile("data/Personage.png", renderer);
    im_ocean.loadFromFile("data/ocean.png", renderer);
    im_forret.loadFromFile("data/arbre.png", renderer);
    im_grass.loadFromFile("data/grass.png", renderer);
    im_maison.loadFromFile("data/maison.png",renderer);
    // FONTS
    font = TTF_OpenFont("data/Text_font.ttf", 50);
    if (font == nullptr)
        font = TTF_OpenFont("../data/Text_font.ttf", 50);
    if (font == nullptr)
    {
        cout << "Failed to load Text_font.ttf! SDL_TTF Error: " << TTF_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
    font_color.r = 50;
    font_color.g = 50;
    font_color.b = 255;
    font_im.setSurface(TTF_RenderText_Solid(font, "Terra", font_color));
    font_im.loadFromCurrentSurface(renderer);
    // SONS
    if (withSound)
    {
        sound = Mix_LoadWAV("data/son.mp3");
        if (sound == nullptr)
            sound = Mix_LoadWAV("../data/son.mp3");
        if (sound == nullptr)
        {
            cout << "Failed to load son.mp3! SDL_mixer Error: " << Mix_GetError() << endl;
            SDL_Quit();
            exit(1);
        }
    }
}


SDLJeu::~SDLJeu()
{
    SDL_Event event;
    while(true)
    {
        while(SDL_PollEvent(&event))
        {
           if(event.type == SDL_QUIT )
           {
            break;
           }
        }

    if (withSound)
    {
        Mix_Quit();
    }
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    }

}
void SDLJeu::sdlAff()
{
    // Remplir l'écran de blanc
    SDL_SetRenderDrawColor(renderer, 230, 240, 255, 255);
    SDL_RenderClear(renderer);
    unsigned int x, y;
    //const Terrain &ter = jeu.getConstTerrain();
    //const Pacman &pac = jeu.getConstPacman();
    //const Fantome &fan = jeu.getConstFantome();

    // Afficher les sprites des murs et des pastilles
    for (x = 0; x < ter.getDimX(); ++x)
    {
        for (y = 0; y < ter.getDimY(); ++y)
        {
            //definer - copy  de case de terrain sur les coordonnais x y 
            Case definer = ter.getCase_FromTerrain(x,y);

            // ajouter les texturess sur renderer 
            switch (definer.getType())
            {
                //case s'il y a grasse
                case Case::Terre:
                    switch(definer.getOccupationType())
                    {
                        //si terrain n'est pas occuper
                        case Case::Aucun:
                        im_grass.draw(renderer, x * TAILLE_SPRITE, y * TAILLE_SPRITE, TAILLE_SPRITE, TAILLE_SPRITE);
                        
                        //si terrain est occuper par une maison
                        case Case::Maison:
                        im_maison.draw(renderer, x * TAILLE_SPRITE, y * TAILLE_SPRITE, TAILLE_SPRITE,TAILLE_SPRITE);
                    
                        //si terrain est occuper par un personnage 
                        case Case::Personnage:
                        im_personage.draw(renderer, per.getX() * TAILLE_SPRITE, per.getY() * TAILLE_SPRITE, TAILLE_SPRITE, TAILLE_SPRITE);

                    }

                //case s'il y a forret
                case Case::Foret:
                    im_forret.draw(renderer, x * TAILLE_SPRITE, y * TAILLE_SPRITE, TAILLE_SPRITE, TAILLE_SPRITE);
                
                //case s'il y a Ocean
                case Case::Ocean:
                    im_ocean.draw(renderer, x * TAILLE_SPRITE, y * TAILLE_SPRITE, TAILLE_SPRITE, TAILLE_SPRITE);
                
                
            }
        }
    }

    // Afficher des enemis en future
    //
    //
    //
    //
    //im_enemis.draw(renderer, fan.getX() * TAILLE_SPRITE, fan.getY() * TAILLE_SPRITE, TAILLE_SPRITE, TAILLE_SPRITE);
    
    // Ecrire un titre par dessus
    SDL_Rect positionTitre;
    positionTitre.x = 270;
    positionTitre.y = 49;
    positionTitre.w = 100;
    positionTitre.h = 30;
    SDL_RenderCopy(renderer, font_im.getTexture(), nullptr, &positionTitre);
}
void SDLJeu::sdlBoucle()
{
    SDL_Event events;
    bool quit = false;
    Uint32 t = SDL_GetTicks(), nt;
    // tant que ce n'est pas la fin ...
    while (!quit)
    {
        // on affiche le jeu sur le buffer cach�
        sdlAff();
        // on permute les deux buffers (cette fonction ne doit se faire qu'une seule fois dans la boucle)
        SDL_RenderPresent(renderer);
    }

}