#include <cassert>
#include <time.h>
#include <stdlib.h>
#include <iostream>
#include <string>

#include "SDLJeu.h"
#include "../Terrain.h"
#include "../Personage.h"
#include "../Case.h"
#include "../Events.h"
#include "../Game.h"

using namespace std;

float temps()
{
    return float(SDL_GetTicks()) / CLOCKS_PER_SEC; // conversion des ms en secondes en divisant par 1000
}
// ============= CLASS SDLJEU =============== //

SDL_Renderer *SDLJeu::getRenderer() const
{
    return renderer;
}

SDLJeu::SDLJeu(unsigned int x, unsigned int y, unsigned int tS = 50)
{
    tailleSprite = tS;
    longeur = x;
    hauteur = y;

    // Initialisation de la SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) < 0)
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
    dimx = longeur * tailleSprite;
    dimy = hauteur * tailleSprite;

    // Creation de la fenetre
    window = SDL_CreateWindow("Terra", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, dimx, dimy, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window == nullptr)
    {
        cout << "Erreur lors de la creation de la fenetre : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr)
    {
        cout << "Erreur lors de la creation de la renderer : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
    // IMAGES FOR TERRAIN
    im_personage.loadFromFile("data/images/Personage.png", renderer);
    im_ocean.loadFromFile("data/images/ocean.png", renderer);
    im_forret.loadFromFile("data/images/arbre.png", renderer);
    im_grass.loadFromFile("data/images/grass.png", renderer);
    im_maison.loadFromFile("data/images/maison.png", renderer);

    // IMAGES MENU
    im_menu.loadFromFile("data/images/menu.png", renderer);
    im_home_bottom.loadFromFile("data/images/home_bottom.png", renderer);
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

    // SONS
    // if (withSound)
    //{
    //   sound = Mix_LoadWAV("data/son.wav");
    //  if (sound == nullptr)
    //      sound = Mix_LoadWAV("../data/son.wav");
    //  if (sound == nullptr)
    //  {
    //      cout << "Failed to load son.mp3! SDL_mixer Error: " << Mix_GetError() << endl;
    //      SDL_Quit();
    //     exit(1);
    //  }
    // }
}

SDLJeu::~SDLJeu()
{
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

void SDLJeu::sdlAff(Terrain *ter, Game game, Event e)
{
    // Remplir l'écran de blanc
    SDL_SetRenderDrawColor(renderer, 15, 170, 255, 255);
    SDL_RenderClear(renderer);
    unsigned int x, y;

    // Afficher les sprites des murs et des pastilles
    for (x = 0; x < ter->getDimX(); ++x)
    {
        for (y = 0; y < ter->getDimY(); ++y)
        {
            // definer - copy  de case de terrain sur les coordonnais x y
            Case definer = ter->getCase_FromTerrain(x, y);

            // ajouter les texturess sur renderer
            switch (definer.getType())
            {
            // case s'il y a grasse
            case Case::Terre:
                switch (definer.getOccupationType())
                {
                // si terrain n'est pas occuper
                case Case::Aucun:
                    im_grass.draw(renderer, x * tailleSprite, y * tailleSprite, tailleSprite, tailleSprite);
                    break;
                // si terrain est occuper par une maison
                case Case::Maison:
                    im_maison.draw(renderer, x * tailleSprite, y * tailleSprite, tailleSprite, tailleSprite);
                    break;
                    // si terrain est occuper par un personnage
                }
                break;

            // case s'il y a forret
            case Case::Foret:
                im_forret.draw(renderer, x * tailleSprite, y * tailleSprite, tailleSprite, tailleSprite);
                break;
            // case s'il y a Ocean
            case Case::Ocean:
                im_ocean.draw(renderer, x * tailleSprite, y * tailleSprite, tailleSprite, tailleSprite);
                break;
            default:
                std::cerr << "Case inconue : " << definer.getType() << std::endl;
                break;
            }
        }
    }
    // affichage de personnage
    for (unsigned int i = 0; i < game.quantitePersonages(); i++)
    {
        Personage *p = game.getPersonage(i);
        im_personage.draw(renderer, p->getX() * tailleSprite, p->getY() * tailleSprite, tailleSprite, tailleSprite);
    }

    // Afficher des enemis en future
    //
    //
    //
    //
    // im_enemis.draw(renderer, fan.getX() * TAILLE_SPRITE, fan.getY() * TAILLE_SPRITE, TAILLE_SPRITE, TAILLE_SPRITE);

    // Ecrire un titre par dessus
    font_color.r = 137;
    font_color.g = 27;
    font_color.b = 27;
    string text = "Tree score: " + to_string(ter->getWood());
    font_im.setSurface(TTF_RenderText_Solid(font, text.c_str(), font_color));
    font_im.loadFromCurrentSurface(renderer);

    SDL_Rect positionTitre;
    positionTitre.x = (longeur - 4) * tailleSprite;
    positionTitre.y = 0;
    positionTitre.w = 100;
    positionTitre.h = 30;
    SDL_RenderCopy(renderer, font_im.getTexture(), nullptr, &positionTitre);

    // MENU AFFICHAGE
    if (e.menuOpen)
    {
        sdlAffMenu();
    }

    // MAISON MENU AFFICHAGE
    if (e.homeMenuIsOpen)
    {
        sdlAffMenuMaison();
    }

    SDL_RenderPresent(renderer);
}
/*
bool SDLJeu::sdlFermeture()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            return true; // Вийти з циклу, якщо користувач закрив вікно
        }
    }
    return false;
}*/

void SDLJeu::sdlAffPersonage(Personage per)
{
    im_personage.draw(renderer, per.getX() * tailleSprite, per.getY() * tailleSprite, tailleSprite, tailleSprite);
    SDL_RenderPresent(renderer);
}

bool SDLJeu::retrouverMaison(Game g, int x, int y)
{
    Terrain *t = g.getTerrain();
    Case definer = t->getCase_FromTerrain(x, y);
    if (definer.getType() == Case::Terre && definer.getOccupationType() == Case::Maison)
    {
        return true;
    }
    return false;
}

void SDLJeu::sdlAffMenu()
{
    SDL_Rect positionTitre;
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
    SDL_RenderCopy(renderer, font_im_menu1.getTexture(), nullptr, &positionTitre);

    font_im_menu2.setSurface(TTF_RenderText_Solid(font, "Construir maison", font_color));
    font_im_menu2.loadFromCurrentSurface(renderer);

    positionTitre.x = longeur * 4 / 5 * tailleSprite + tailleSprite;
    positionTitre.y = tailleSprite + 20;
    positionTitre.w = 120;
    positionTitre.h = 30;
    SDL_RenderCopy(renderer, font_im_menu2.getTexture(), nullptr, &positionTitre);
}

void SDLJeu::sdlAffMenuMaison()
{
    SDL_Rect positionTitre;
    im_menu.draw(renderer, longeur * 4 / 5 * tailleSprite, 0, longeur / 5 * tailleSprite, hauteur * tailleSprite);
    im_home_bottom.draw(renderer, longeur * 4 / 5 * tailleSprite, tailleSprite, tailleSprite, tailleSprite);
    font_color.r = 0;
    font_color.g = 0;
    font_color.b = 0;

    font_im_menu1.setSurface(TTF_RenderText_Solid(font, "Menu maison", font_color));
    font_im_menu1.loadFromCurrentSurface(renderer);

    positionTitre.x = longeur * 4 / 5 * tailleSprite + 2 * tailleSprite;
    positionTitre.y = 0;
    positionTitre.w = 110;
    positionTitre.h = 40;
    SDL_RenderCopy(renderer, font_im_menu1.getTexture(), nullptr, &positionTitre);

    font_im_menu2.setSurface(TTF_RenderText_Solid(font, "Cree personage", font_color));
    font_im_menu2.loadFromCurrentSurface(renderer);

    positionTitre.x = longeur * 4 / 5 * tailleSprite + tailleSprite;
    positionTitre.y = tailleSprite + 20;
    positionTitre.w = 120;
    positionTitre.h = 30;
    SDL_RenderCopy(renderer, font_im_menu2.getTexture(), nullptr, &positionTitre);
}

void SDLJeu::boucle()
{
    Event ev;
    Game game(longeur, hauteur);
    Personage p(10, 10);
    while (!ev.fermer)
    {
        // DECLARATUON DES EVENTS
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                ev.fermer = true;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE)
                {
                    ev.renouveller();
                }
                else
                {
                    ev.sourisClique = false;
                    ev.clavierClique = true;
                    ev.derniereTouche = static_cast<char>(event.key.keysym.sym);
                }
                break;
            case SDL_MOUSEBUTTONDOWN:
                ev.clavierClique = false;
                ev.sourisClique = true;
                ev.propreX = event.button.x;
                ev.propreY = event.button.y;
                ev.sourisX = ((int)ev.propreX + 1) / tailleSprite;
                ev.sourisY = ((int)ev.propreY + 1) / tailleSprite;
                break;
            default:
                break;
            }
        }

        // UPDADE DE JEU
        game.update(ev);

        // ACTION DES TOUCHES
        if (ev.clavierClique)
        {
            switch (ev.derniereTouche)
            {
            case 'p':
                // CREATION PERSONAGE
                ev.homeInConstruction = false;
                game.addPersonage(p);
                break;
            case 'm':
                // OPEN MENU
                ev.homeInConstruction = false;
                ev.menuOpen = !ev.menuOpen;
                ev.homeInConstruction = !ev.homeInConstruction;
                break;
            default:
                break;
            }
        }

        // ACTIONS AVEC CLIQUE SURIS
        if (ev.sourisClique)
        {

            // VERIFICATION SI ON CLIQUE SUR LA MAISON
            if (ev.homeMenuIsOpen == false)
            {
                ev.homeMenuIsOpen = retrouverMaison(game, ev.sourisX, ev.sourisY);
            }

            // ACTION POUR LE MENU
            if (ev.menuOpen)
            {
                ev.homeMenuIsOpen = false;

                if ((ev.propreX >= longeur * 4 / 5 * tailleSprite && ev.propreX <= (longeur * 4 / 5 * tailleSprite + tailleSprite + 120)) && (ev.propreY >= tailleSprite && ev.propreY <= tailleSprite * 2))
                {
                    ev.homeInConstruction = true;
                    ev.menuOpen = false;
                }
                ev.sourisClique = false;
                ev.sourisX = NULL;
                ev.sourisY = NULL;
            }

            // CREATION DE PERSONAGE
            if (ev.personageInCreation)
            {
                ev.homeMenuIsOpen = false;
                Personage p1(ev.sourisX, ev.sourisY);
                game.addPersonage(p1);
                ev.personageInCreation = false;
                ev.sourisClique = false;
                ev.sourisX = NULL;
                ev.sourisY = NULL;
                p1.~Personage();
            }

            // CREATION DE PERSONAGE
            /*if (ev.personageInCreation)
            {
                ev.homeMenuIsOpen = false;
                Personage p1(ev.sourisX, ev.sourisY);
                game.addPersonage(p1);
                ev.personageInCreation = false;
                ev.sourisClique = false;
                ev.sourisX = NULL;
                ev.sourisY = NULL;
                p1.~Personage();
            }*/

            // ACTION POUR LE MENU DE MAISON
            if (ev.homeMenuIsOpen)
            {
                ev.menuOpen = false;
                if ((ev.propreX >= longeur * 4 / 5 * tailleSprite && ev.propreX <= (longeur * 4 / 5 * tailleSprite + tailleSprite + 120)) && (ev.propreY >= tailleSprite && ev.propreY <= tailleSprite * 2))
                {
                    ev.personageInCreation = true;
                    ev.homeMenuIsOpen = false;
                }

                ev.sourisClique = false;
                ev.sourisX = NULL;
                ev.sourisY = NULL;
            }
        }

        // CONSTUIR MAISON
        /*if (ev.homeInConstruction)
        {
            if (ev.sourisClique)
            {
                Terrain *t = game.getTerrain();
                t->buildHouse_onTerrain(ev.sourisX, ev.sourisY);
                ev.homeInConstruction = false;
                t = nullptr;
            }
        }*/

        // AFFICAHGE DE JEU
        sdlAff(game.getTerrain(), game, ev);

        // destruction d`events
        ev.derniereTouche = NULL;
        ev.clavierClique = false;
        ev.sourisClique = false;
        ev.derniereTouche = NULL;
        ev.clavierClique = false;
        ev.sourisY = NULL;
        ev.sourisY = NULL;
    }
}