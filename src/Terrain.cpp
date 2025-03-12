#include<iostream>
#include "Terrain.h"
#include <vector>

#include <cassert> //for assert
#include <cstdlib>  // For rand()
#include <ctime>    // For time()
using namespace std;

Terrain::Terrain(unsigned int width, unsigned int height)
{
    wood=0;
    dx=width;
    dy=height;
    
    grid = std::vector<std::vector<Type>>(height, std::vector<Type>(width, Ocean));

        initializeTerrain();
    
}

void Terrain::initializeTerrain() {

    int totalTerreCells = 0;
    for (int y = 1; y < dy - 1; y++) {
        for (int x = 1; x < dx - 1; x++) {
            grid[y][x] = Terre; 
             totalTerreCells++;
        }
    }
    int numForet = totalTerreCells * 0.3;

    srand(static_cast<unsigned int>(time(0)));

    
    int placedForet = 0;
    while (placedForet < numForet) {
        int randY = rand() % (dy - 2) + 1;  
        int randX = rand() % (dx - 2) + 1;  

        
        if (grid[randY][randX] == Terre) {
            grid[randY][randX] = Foret; 
            placedForet++;  
        }
    }
}

const std::vector<std::vector<Terrain::Type>>& Terrain::getGrid() const
 {
    return grid; 
}



void Terrain::cutForest(unsigned int & wood, unsigned int x, unsigned int y)
{

  

    if (x >= 1 && x < dx - 1 && y >= 1 && y < dy - 1 && grid[y][x] == Foret) {
        
        grid[y][x] = Terre;

        
        wood++;
    }  
}


void Terrain:: buildHouse(unsigned int & wood, unsigned int x, unsigned int y)
{

 if (wood>=5 && x >= 1 && x < dx - 1 && y >= 1 && y < dy - 1 && grid[y][x] == Terre){

    grid[y][x] = Maison;
    wood=wood-5;
 }
}

 void Terrain:: destroyHouse(unsigned int x, unsigned int y)
 {
    if (x >= 1 && x < dx - 1 && y >= 1 && y < dy - 1 && grid[y][x] == Maison){

        grid[y][x] = Terre;

 }

 }



/*switch (grid[y][x]) {
    case Ocean:
        // Handle Ocean case (e.g., leave as it is)
        break;
    case Terre:
        // Handle Terre case (e.g., change to Forest or something else)
        break;
    case Forest:
        // Handle Forest case
        break;
    default:
        // Handle any other unknown case
        break;
}
*/















