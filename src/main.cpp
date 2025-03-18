#include "Personnage.h"
#include "Terrain.h"
#include "Personage.h"
#include <iostream>
using namespace std;

int main()
{
    Terrain t(4, 4);
    Personnage p(2, 2);
    // inserer affichage terrain
    cout << "Ou vous voulez aller" << endl;
    cin >> x >> y;
    p.move(x, y);
}