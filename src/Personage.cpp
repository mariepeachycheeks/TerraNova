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

void Personage::setBusyCuting(bool val)
{
    busyCuting = val;
}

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

    if (busyCuting)
    {
        if (chronCut.hasElapsed())
        {
            busyCuting = false;
            cout << "Je coupe plus " << busyCuting << endl;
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
            moveToX = e.sourisX;
            moveToY = e.sourisY;
            pathPersonage = findWay(e.sourisX, e.sourisY);
            movePersonnage = true;
            // move(e.sourisX, e.sourisY, path, chron);
            // indexPath = 0;
            chosen = false;
        }
    }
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

            if (((type == 2) || (type == 3)) && !(busyCuting))
            {
                busyCuting = true;
                chronCut.defineInterval(3000);
                cout << "Je coupe " << busyCuting << endl;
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

/*
struct Node
{
    int x, y;
    int g, h, f; // g - from start to current node, h - estiated cost to goal, f = g+h
    Node *parent;
    Node(int x, int y, int g, int h, Node *parent = nullptr)
        : x(x), y(y), g(g), h(h), f(g + h), parent(parent) {}
};

struct CompareNodes
{
    bool operator()(const Node *a, const Node *b)
    {
        return a->f > b->f; // Lower f value has higher priority
    }
};

double heuristic(int x1, int y1, int x2, int y2)
{
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}*/
/*
void Game::moveOnePersonage(unsigned int positionPersonnage, int xFin, int yFin)
{
    personages[positionPersonnage].move(xFin, yFin);
}

vector<Pair> Game::findWayA(int xStart, int yStart, int xFin, int yFin)
{
    vector<Pair> path;
    int currX = xStart, currY = yStart;
    vector<Pair> directions;
    directions.push_back(make_pair(0, 1));
    directions.push_back(make_pair(0, -1));
    directions.push_back(make_pair(1, 0));
    directions.push_back(make_pair(-1, 0));
    directions.push_back(make_pair(1, 1));
    directions.push_back(make_pair(1, -1));
    directions.push_back(make_pair(-1, 1));
    directions.push_back(make_pair(-1, -1));

    // open list nodes a exploresr
    // closed list nodes deja explore
    priority_queue<Node *, vector<Node *>, CompareNodes> openList;
    map<Pair, Node *> allNodes;
    set<Pair> closedList;

    Node *startNode = new Node(currX, currY, 0, heuristic(currX, currY, xFin, yFin));
    openList.push(startNode);
    allNodes[make_pair(xStart, yStart)] = startNode;

    while (!openList.empty())
    {
        Node *current = openList.top(); // Get the node with the lowest f value from openList
        openList.pop();                 // Remove that node from the openList

        // If we reached the goal, reconstruct the path
        if (current->x == xFin && current->y == yFin)
        {
            while (current != nullptr)
            {
                path.push_back(make_pair(current->x, current->y)); // Add current node to path
                current = current->parent;                         // Move to the parent node
            }
            reverse(path.begin(), path.end()); // Reverse the path (since we built it backwards)
            return path;                       // Return the path to the goal
        }

        closedList.insert({current->x, current->y}); // Add the current node to closedList

        for (auto &dir : directions)
        {
            int newX = current->x + dir.first;
            int newY = current->y + dir.second;

            // Check boundaries and if occupied A FINIR8!!!!!!!!!!!
            // if (newX < 0 || newY < 0 || newX >= terrain.dx || newY >= terrain.dy || terrain.grid[newX][newY].isOccupied() || !terrain.isTerre(newX, newY))
            // continue;

            // Skip nodes already evaluated
            if (closedList.find({newX, newY}) != closedList.end())
                continue;

            int newG = current->g;

            if (dir.first == 0 || dir.second == 0)
            {
                newG += 10;
            }
            else
            {
                newG += 14;
            }

            int newH = heuristic(newX, newY, xFin, yFin);

            // If the node is already in openList with a lower g, ignore it
            if (allNodes.count({newX, newY}) && allNodes[{newX, newY}]->g <= newG)
                continue;

            // Create new node
            Node *neighbor = new Node(newX, newY, newG, newH, current);
            openList.push(neighbor);
            allNodes[{newX, newY}] = neighbor;
        }
    }

    // No path found
    return {};
}

void Game::move(unsigned int positionPersonnage, int xFin, int yFin)
{
    // vector<pair<int, int>> path = findWay(xFin, yFin);
    vector<Pair> path = Game::findWayA(personages[positionPersonnage].getX(), personages[positionPersonnage].getY(), xFin, yFin);
    // cout pour debugger
    cout << "Path: ";
    for (int i = 0; i < path.size(); i++)
    {
        cout << "(" << path[i].first << ", " << path[i].second << ") ";
    }

    cout << endl;
    while (!path.empty())
    {
        Pair currentPair = path.front();
        personages[positionPersonnage].moveOneSquare(currentPair.first, currentPair.second);
        // cout pour debbuger
        cout << "(" << currentPair.first << ", " << currentPair.second << ") ";
        path.erase(path.begin());
    }
}*/