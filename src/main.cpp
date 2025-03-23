#include "Personage.h"
#include "Terrain.h"
#include "Personage.h"
#include "Maison.h"
#include <iostream>
using namespace std;

int main()
{
    int x;
    int y;
    Terrain t(10, 10);
    t.afficherTerrain();


    //cout<<"case"<<t.getCase_FromTerrain( 2,  2); treba affichuvati

    Personage p(4, 3);
     Maison m(2, 2);

    m.isInside(p);
    m.personageEnter(9);
    m.personageExit(2);

    m.personageExit(3);

    m.damage(20);
   
  
    t.cutForest_onTerrain(3, 3);
    t.cutForest_onTerrain(6, 9);
    t.cutForest_onTerrain(3, 6);
    t.cutForest_onTerrain(6, 8);
    t.cutForest_onTerrain(7, 8);
    t.cutForest_onTerrain(3, 7);
    t.cutForest_onTerrain(4, 8);
    t.cutForest_onTerrain(4, 4);
    t.cutForest_onTerrain(3, 5);
    t.cutForest_onTerrain(3, 4);
    t.cutForest_onTerrain(3, 8);
    t.cutForest_onTerrain(6, 4);

    t.cutForest_onTerrain(3, 2);
    t.cutForest_onTerrain(6, 8);
    t.cutForest_onTerrain(3, 5);
    t.cutForest_onTerrain(6, 7);
    t.cutForest_onTerrain(7, 7);
    t.cutForest_onTerrain(3, 6);
    t.cutForest_onTerrain(4, 7);
    t.cutForest_onTerrain(4, 3);
    t.cutForest_onTerrain(3, 4);
    t.cutForest_onTerrain(3, 3);
    t.cutForest_onTerrain(3, 7);
    t.cutForest_onTerrain(6, 3);

    t.cutForest_onTerrain(4, 2);
    t.cutForest_onTerrain(7, 8);
    t.cutForest_onTerrain(4, 5);
    t.cutForest_onTerrain(7, 7);
    t.cutForest_onTerrain(8, 7);
    t.cutForest_onTerrain(4, 6);
    t.cutForest_onTerrain(5, 7);
    t.cutForest_onTerrain(6, 3);
    t.cutForest_onTerrain(4, 4);
    t.cutForest_onTerrain(4, 3);
    t.cutForest_onTerrain(4, 7);
    t.cutForest_onTerrain(7, 3);


    t.cutForest_onTerrain(4, 1);
    t.cutForest_onTerrain(7, 7);
    t.cutForest_onTerrain(4, 4);
    t.cutForest_onTerrain(7, 6);
    t.cutForest_onTerrain(8, 6);
    t.cutForest_onTerrain(4, 7);
    t.cutForest_onTerrain(5, 6);
    t.cutForest_onTerrain(6, 4);
    t.cutForest_onTerrain(4, 3);
    t.cutForest_onTerrain(4, 2);
    t.cutForest_onTerrain(4, 6);
    t.cutForest_onTerrain(7, 2);
    
    
     t.afficherTerrain();

     t.updateForest();
     t.afficherTerrain();
    //t.cutForest(7, 8);


    //t.buildHouse_onTerrain(5, 5);
    t.buildHouse_onTerrain(2, 5);
    t.buildHouse_onTerrain(7, 5);
    t.buildHouse_onTerrain(9, 5);
    t.buildHouse_onTerrain(4, 5);
    //t.afficherTerrain_Occup();



   // t.destroyHouse_onTerrain();
    //t.destroyHouse_onTerrain(2, 5);
   // t.destroyHouse_onTerrain(7, 5);
    //t.destroyHouse_onTerrain(9, 5);
    //t.destroyHouse_onTerrain(4, 5);

    //t.afficherTerrain_Occup();
    //t.destroyHouse_onTerrain(5, 5);
    
    
    //t.afficherTerrain();
    // inserer affichage terrain
    cout << "Ou vous voulez aller" << endl;
    cin >> x >> y;
    p.move(x, y);
}

