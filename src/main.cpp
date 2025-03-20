#include "Personage.h"
#include "Terrain.h"
#include "Game.h"
#include <iostream>
using namespace std;

int main()
{ /*
     int x;
     int y;
     Terrain t(5, 5);
     t.afficherTerrain();
     Personage p(2, 2);


     t.cutForest(3, 3);

     t.afficherTerrain();
     //t.cutForest(7, 8);


     t.buildHouse(5, 5);
     t.destroyHouse(5, 5);


     t.afficherTerrain();
     // inserer affichage terrain
     cout << "Ou vous voulez aller" << endl;
     cin >> x >> y;
     p.move(x, y);

     */

    Game g(5, 5);
    // g.gameAfficherTerrain();
    g.getTerrain()->afficherTerrain();
    cout << "Ou vous voulez aller" << endl;
    int x, y;
    g.update(1, 1);
    cin >> x >> y;
    g.update(x, y);
}