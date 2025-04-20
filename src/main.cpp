#include "Personage.h"
#include "Terrain.h"
#include "Events.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[])
{
    Event e;
    int x;
    int y;
    Terrain t(10, 10);
    t.afficherTerrain();
    Personage p(2, 2);

   
     t.cutForest_onTerrain(3, 8);
    t.cutForest_onTerrain(4, 8);
    t.cutForest_onTerrain(5, 8);
    t.cutForest_onTerrain(6, 8);
    t.cutForest_onTerrain(3, 2);
    t.cutForest_onTerrain(7, 3);
    t.cutForest_onTerrain(7, 5);
    t.cutForest_onTerrain(3, 6);

    t.cutForest_onTerrain(6, 8);
    t.cutForest_onTerrain(5, 3);
    t.cutForest_onTerrain(6, 7);
    t.cutForest_onTerrain(3, 1);
    t.cutForest_onTerrain(7, 8);
    t.cutForest_onTerrain(7, 9);
    t.cutForest_onTerrain(3, 3);

    t.cutForest_onTerrain(6, 8);
    t.cutForest_onTerrain(4, 3);
    t.cutForest_onTerrain(7, 7);
    t.cutForest_onTerrain(6, 1);
    t.cutForest_onTerrain(6, 8);
    t.cutForest_onTerrain(4, 9);

    


    t.afficherTerrain();

    t.buildHouse_onTerrain(2, 5,e);
    t.buildHouse_onTerrain(3, 5,e);
    t.buildHouse_onTerrain(4, 5,e);
    t.buildHouse_onTerrain(7, 5,e);

    t.afficherTerrain_Occup();
   // cout<<"i am here "<<endl;

    /*t.getHouses();

    t.destroyHouse_onTerrain( t.houses[0]);
    t.afficherTerrain_Occup();*/


    const std::vector<Maison>& myHouses = t.getHouses();  // Get houses list
 cout << "Taille actuelle de houses: " << myHouses.size() << endl;

if (!t.getHouses().empty()) {  // Vérifier que le tableau n'est pas vide
    t.destroyHouse_onTerrain(t.getHouses().front());  
    std::cout << "Maison détruite avec succès !" << std::endl;
} else {
    std::cout << "Aucune maison à détruire." << std::endl;
}


 cout << "Taille actuelle de houses: " << myHouses.size() << endl;

           // Access the first house
t.afficherTerrain_Occup();

   // t.buildHouse(5, 5);
    //t.destroyHouse(5, 5);
    
    
    //t.afficherTerrain();
    // inserer affichage terrain
    //cout << "Ou vous voulez aller" << endl;
    //cin >> x >> y;
    //p.move(x, y);
}

