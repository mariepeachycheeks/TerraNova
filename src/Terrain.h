#ifndef _Terrain_H
#define _Terrain_H
#include "Case.h"
#include "Maison.h"
#include "Events.h"
#include "Personage.h"
#include "Chronolog.h"
#include <vector>
using namespace std;

typedef vector<Case> TabCase;

class Terrain

{

private:
    unsigned int wood;
    unsigned int mais;
    unsigned int dx, dy;

    unsigned int initialNB_Forest;
    unsigned int initialNB_Mais;

    vector<TabCase> grid; // grid is our 2D vector
    vector<Maison> houses;

    Chronolog chronCut;

public:
    Terrain(unsigned int width, unsigned int height);

    unsigned int getDimX() const;

    unsigned int getDimY() const;

    Case &getCase_FromTerrain(unsigned int x, unsigned int y);
    const Case *getCase_FromTerrainConst(unsigned int x, unsigned int y) const;

    const vector<TabCase> &getGrid() const;
    const vector<Maison> &getHouses() const;

    void afficherTerrain() const;

    void afficherTerrain_Occup() const;

    size_t getMaisonCount() const;

    const bool isTerre(unsigned int x, unsigned int y) const;

    bool isValidCase(unsigned int x, unsigned int y);

    void cutForest_onTerrain_newVersion(Event e);

    void cutForest_onTerrain(unsigned int x, unsigned int y);

    void buildHouse_onTerrain(unsigned int x, unsigned int y, Event & ev);

    // void raiseMais_onTerrain(unsigned int x, unsigned int y);

    void cutMais_onTerrain(unsigned int x, unsigned int y);

    bool radarHouse(Event &e, Personage p);

    void destroyHouse_onTerrain(const Maison &m); // dorobiti

    unsigned int countForet() const;

    unsigned int countMais() const;

    void updateForest_Mais();

    void updateTerrain(Event e, const vector<Personage> *personages);

    const unsigned int getWood();

    const unsigned int getMais();

    void minusMais();

    void occupyPersonnage(unsigned int x, unsigned int y);
    void clearOccupation(int x, int y);
    void clearOccupyByPersonage(int x, int y);

    // void forestUpdate();
};

#endif