#ifndef _Terrain_H
#define _Terrain_H

#include <vector>


class Terrain 

{
 

public:
    
    enum Type {
         
        Terre = 0,  
        Ocean = 1, 
        Foret = 2,  
        Maison = 3  
    };

private:
    unsigned int wood;
    unsigned int dx, dy;
    std::vector<std::vector<Type>> grid; //grid is our 2D vector


public:
    
    Terrain(unsigned int width, unsigned int height);

    void initializeTerrain();

    const std::vector<std::vector<Type>>& getGrid() const;

    void cutForest(unsigned int & wood, unsigned int x, unsigned int y);

    void buildHouse(unsigned int & wood, unsigned int x, unsigned int y);

    void destroyHouse(unsigned int & wood, unsigned int x, unsigned int y);

};

#endif
