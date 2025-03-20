#ifndef _Terrain_H
#define _Terrain_H
#include "Case.h"
#include <vector>
using namespace std;

class Terrain 

{
    
private:

    unsigned int wood;
    unsigned int dx, dy;

    vector< vector<Case> > grid; //grid is our 2D vector


public:
    
    Terrain(unsigned int width, unsigned int height);

    unsigned int getDimX() const;

    unsigned int getDimY() const;

    Case& getCase_FromTerrain( unsigned int x,  unsigned int y) ;

    const std::vector<std::vector<Case> >& getGrid() const;

    void afficherTerrain() const;

    bool isTerre(unsigned int x, unsigned int y);

    bool isValidCase(unsigned int x, unsigned int y);

    void cutForest(unsigned int x, unsigned int y);

    void buildHouse(unsigned int x, unsigned int y);

    void destroyHouse(unsigned int x, unsigned int y);

    //void forestUpdate();
};

#endif
