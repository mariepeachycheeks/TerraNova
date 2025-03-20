#include<iostream>
#include "Terrain.h"
#include "Case.h"
#include <vector>


//#include "winTxt.h"
//#include "txtJeu.h"

#include <cassert> //for assert
#include <cstdlib>  // For rand()
#include <ctime>    // For time()
using namespace std;

Terrain::Terrain(unsigned int width, unsigned int height)
{

    wood = 0;
    dx = width;
    dy = height;

    grid.resize(width);
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            grid[i].push_back(Case(i, j, Case::Ocean));
        }
    }

    srand(static_cast<unsigned int>(std::time(0)));

    
    int terreWidth = width * 0.6;
    int terreHeight = height * 0.6;

   
    int startX = (width - terreWidth) / 2;
    int startY = (height - terreHeight) / 2;

    
    for (int i = startX; i < startX + terreWidth; i++) {
        for (int j = startY; j < startY + terreHeight; j++) {
            grid[i][j].initializeCase_Terre();
        }
    }

    
    int totalTerreCells = terreWidth * terreHeight;
    int numForests = totalTerreCells * 0.3;

    int forestCount = 0;
    while (forestCount < numForests) {
        int x = startX + (rand() % terreWidth);
        int y = startY + (rand() % terreHeight);

        if (grid[x][y].getType() == Case::Terre) { 
            grid[x][y].initializeCase_Foret();
            forestCount++;
        }
    }
}

 unsigned int Terrain:: getDimX() const
{
    return dx;
}


 unsigned int Terrain:: getDimY() const
{
    return dy;
}


void Terrain:: afficherTerrain() const
{

int countO = 0, countF = 0, countT = 0;
    for (int i = 0; i < dy; ++i) {
        for (int j = 0; j < dx; ++j) {
            cout << grid[i][j].getType() << " ";
            if (grid[i][j].getType() == Case::Ocean) countO++;
            
            if (grid[i][j].getType() == Case::Foret) countF++;
               
            if (grid[i][j].getType() == Case::Terre) countT++;
               
        }
        
        cout << endl;
    }



    cout<<"ocean "<<countO<<endl;
    cout<<"foret "<<countF<<endl;
    cout<<"terre "<<countT<<endl;

    cout<<"wood "<<wood<<endl;


}



const vector<vector<Case> > & Terrain::getGrid() const
 {
    return grid; 
}

bool Terrain:: isTerre(unsigned int x, unsigned int y)
{

    if (grid[x][y].getType() == Case::Terre) {
            return true;  
        }
        
        return false;  
    

}


bool Terrain::isValidCase(unsigned int x, unsigned int y) 
{
    return x >= 0 && x < grid.size() && y >= 0 && y < grid[0].size();
}


void Terrain:: cutForest(unsigned int x, unsigned int y)
{
  if (isValidCase(x, y)) {
        if (grid[x][y].cutForest()) {
            wood += 5;
        }
       
    }
    cout<<"wood after cut "<<wood<<endl;

}

 void Terrain::buildHouse(unsigned int x, unsigned int y)
 {
    if (isValidCase(x, y)) {
        if (grid[x][y].buildHouse() && wood>=15) {
             wood -= 15;
        }
       
    }
    cout<<"wood after building "<<wood<<endl;



 }


void Terrain::destroyHouse(unsigned int x, unsigned int y)
 {
    if (isValidCase(x, y)) {
        if (grid[x][y].destroyHouse()) {
             
        }
       
    }
    
 }


Case& Terrain:: getCase_FromTerrain( unsigned int x,  unsigned int y) 
{
    return (grid[x][y].getCase());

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















