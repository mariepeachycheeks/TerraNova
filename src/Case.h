#ifndef _CASE_H
#define _CASE_H

#include "Maison.h"

class Case
{

public:
    enum Type_Case
    {

        Terre = 0,
        Ocean = 1,
        Foret = 2,
        Mais = 3

    };

    enum Type_Occup
    {
        Aucun = 3,
        Maison = 4,
        Personnage = 5,
        Autre = 6

    };

private:
    unsigned int x, y;
    Type_Case caseType;
    Type_Occup occupationType;
    bool occupationPersonage = false;

public:
    Case();

    Case(unsigned int x_given, unsigned int y_given, Type_Case caseType_given);

    Case &getCase();
    const Case *getCaseConst() const;

    void initializeCase_Terre();
    void initializeCase_Ocean();
    void initializeCase_Foret();
    void initializeCase_Mais();

    Type_Case getType() const;
    const bool isOccupied() const;
    const bool isOcean() const;
    Type_Occup getOccupationType() const;
    void occupyPersonnage();
    bool cutForest();
    bool raiseMais();
    bool cutMais();
    bool buildHouse();
    bool destroyHouse();
    void clearOccupation();
    void clearOccupyByPersonage();
    bool occupiedByPersonage() const;
    ;
};

#endif