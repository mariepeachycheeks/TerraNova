#include <iostream>
#include "Personage.h"
#include "Maison.h"

#include "Chronolog.h"
#include "Case.h"
#include <unistd.h>
#include <SDL2/SDL.h>
#include "Events.h"
#include "Terrain.h"
using namespace std;
typedef pair<int, int> Pair;
typedef vector<Case> TabCase;
Personage::Personage()
{
    m_x = m_y = 1; // Default starting position (1, 1)
    cout << "Position personnage " << m_x << " " << m_y << endl;
    chosen = false;
    movePersonnage = false;
    // pathPersonage = {};
}

Personage::Personage(int x, int y)
{
    m_x = x;
    m_y = y;
    // debug cout
    cout << "Personnage positionné " << m_x << "  " << m_y << endl;
    chosen = false;
    movePersonnage = false;
    // pathPersonage = {};
}

bool Personage::getcacheDansMaison() const
{
    return cacheDansMaison;
}
void Personage::setcacheDansMaison(bool val)
{
    cacheDansMaison = val;
}

void Personage::setBusyCutingMais(bool val)
{
    busyCutingMais = val;
}
void Personage::setBusyCutingTree(bool val)
{
    busyCutingTree = val;
}

bool Personage::getBusyCutingTree() { return busyCutingTree; }

bool Personage::getBusyCutingMais() { return busyCutingMais; }

vector<Pair> Personage::findWay(int xFin, int yFin)
{
    vector<Pair> path;

    int currX = m_x, currY = m_y; // Starting position

    // Move horizontally first
    while (currX != xFin)
    {
        currX += (xFin > currX) ? 1 : -1;
        path.push_back(make_pair(currX, currY));
    }

    // Move vertically next
    while (currY != yFin)
    {
        currY += (yFin > currY) ? 1 : -1;
        path.push_back(make_pair(currX, currY));
    }

    // cout pour debugger
    /*cout << "Path: ";
     for (int i = 0; i < path.size(); i++)
     {
         cout << "(" << path[i].first << ", " << path[i].second << ") ";
     }*/

    return path;
}
/*void Personage::move(int xFin, int yFin, vector<Pair> path, Chronolog chron)
{
     Set the time interval to 10 milliseconds
    chron.defineInterval(10);

    if (path.empty())
        path = findWay(xFin, yFin);

    if (!path.empty())
    {
        chron.defineInterval(5);
        cout << "Personnage " << m_x << " " << m_y << endl;
        Pair pair = path.front();
        path.erase(path.begin());
        cout << "(" << pair.first << ", " << pair.second << ") ";
        // SDL_Delay(20);
        if (chron.hasElapsed())
            moveOneSquare(pair.first, pair.second);
        move(xFin, yFin, path, chron);
    }*/
/*Pair pair = path.front();
cout << "(" << pair.first << ", " << pair.second << ") ";

if (pair.first != xFin && pair.second != yFin)
{
    Pair pair = path.front();
    // if (chron.hasElapsed())
    //{
    SDL_Delay(150);
    cout << "renre dans la boucle" << xFin << " " << yFin << endl;
    moveOneSquare(pair.first, pair.second);
    //}
    cout << "(" << pair.first << ", " << pair.second << ") ";

    path.erase(path.begin());
}
moveOneSquare(xFin, yFin);*/

// Check if enough time has passed before moving
// Mettre now
/*if (chron.hasElapsed())
{
    moveOneSquare(currentPair.first, currentPair.second);
}

// Debugging output
cout << "(" << currentPair.first << ", " << currentPair.second << ") ";

path.erase(path.begin());
}*/


bool Personage::getBusyCuting()
{
    return busyCuting;
}

void Personage::moveOneSquare(int posX, int posY)
{

    m_x = posX;
    m_y = posY;
    // cout << "Moved to: (" << m_x << ", " << m_y << ")" << endl;
    //  SDL_Delay(150);
}

void Personage::updatePersonage(Event e, const vector<Maison> *maisons, Terrain *terre)

{

    const vector<TabCase> &grid = terre->getGrid();

    // cout << "updatePersonnage";
    // int indexPath;

    if (busyCutingMais || busyCutingTree)
    {
        if (chronCut.hasElapsed())
        {
            busyCutingMais = false;
            busyCutingTree = false;
            // cout << "Je coupe plus " << busyCuting << endl;
        }
        else
            return;
    }
    if (!(cacheDansMaison))
    {
        for (const Maison maison : *maisons)
        {

            if (maison.isInside(m_x, m_y))
            {
                cacheDansMaison = true;
                cout << "Personage " << m_x << " " << m_y << " caché";
                break;
            }
        }
    }
    if (e.sourisClique)
    {

        chron.defineInterval(20);

        if ((e.sourisX == m_x) && (e.sourisY == m_y))
        {
            chosen = true; // ajouter sleep for
            // cout << "i have chosen a parsonnage" << endl;
        }
        if ((chosen == true) && ((e.sourisX != m_x) || (e.sourisY != m_y)))
        {
            /*for (int i = 0; i < enemies->size(); i++)
            {
                int x = (*enemies)[i].getX();
                int y = (*enemies)[i].getY();
                if (x == e.sourisX && y == e.sourisY)
                {
                    killingEnemy = true;
                    indexEnemyToKill = i;
                    break;
                }
            }*/
            // if (!killingEnemy)
            //{
            moveToX = e.sourisX;
            moveToY = e.sourisY;
            pathPersonage = findWay(e.sourisX, e.sourisY);
            movePersonnage = true;
            // move(e.sourisX, e.sourisY, path, chron);
            // indexPath = 0;
            chosen = false;
        }
    }

    /*if (killingEnemy)
    {
        killPersonage(&(*enemies)[indexEnemyToKill]);
    }*/
    if (movePersonnage)
    {
        if (cacheDansMaison)
        {
            cacheDansMaison = false;
            cout << "I dont hide anymore" << endl;
        }
        // cout << "vasy" << endl;
        if (indexPathPersonage >= pathPersonage.size())

        {
            // cout << indexPathPersonage << " index" << endl;
            movePersonnage = false;
            indexPathPersonage = 0;
            int type = grid[m_x][m_y].getType();

            if ((type == 2) && !(busyCutingTree))
            {
                busyCutingTree = true;
                chronCut.defineInterval(3000);
                // cout << "Je coupe " << busyCuting << endl;
            }

            else if ((type == 3) && !(busyCutingMais))
            {
                busyCutingMais = true;
                chronCut.defineInterval(3000);
                // cout << "Je coupe " << busyCuting << endl;
            }
        }
        if (chron.hasElapsed())
        {
            // cout << indexPathPersonage << " index" << endl;

            Pair pair = pathPersonage[indexPathPersonage];
            // if (!(busyCuting))
            moveOneSquare(pair.first, pair.second);
            indexPathPersonage++;
            cout << indexPathPersonage << endl;
            // chron.defineInterval(5);
        }
    }
}

void Personage::killPersonage(Personage *closestPersonage)
{
    int dx = closestPersonage->getX() - m_x;
    int dy = closestPersonage->getY() - m_y;

    if (abs(dx) < 1 && abs(dy) < 1)
    {
        closestPersonage->enemyAlive = false;
    }

    else if (abs(dx) > abs(dy))
    {
        int newX;
        if (dx > 0)
        {
            newX = m_x + 1; // Move right
        }
        else
        {
            newX = m_x - 1; // Move left
        }
        if (chron.hasElapsed())
            moveOneSquare(newX, m_y);
    }
    else
    {
        int newY;
        if (dy > 0)
        {
            newY = m_y + 1; // Move right
        }
        else
        {
            newY = m_y - 1; // Move left
        }
        if (chron.hasElapsed())
            moveOneSquare(m_x, newY);
    }
}