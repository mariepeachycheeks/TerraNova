#ifndef _CHRONOLOG_H
#define _CHRONOLOG_H

#include <ctime>
#include <iostream>
using namespace std;
#include <chrono>

class Chronolog
{
     private:
     chrono::milliseconds interval; 
     chrono::time_point<chrono::steady_clock> lastTime; 

public:
   
    Chronolog(unsigned int intervalMs) {
    interval = chrono::milliseconds(intervalMs);
    lastTime = chrono::steady_clock::now();
    }

    bool hasElapsed() {
         cout << "hasElapsed() appelé !" << endl;
        auto now = std::chrono::steady_clock::now(); 

        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTime);

        cout << "Temps écoulé : " << elapsed.count() << " ms, Intervalle : " << interval.count() << " ms" << endl;

        if (elapsed.count() >= interval.count()) {
            lastTime = now; 
            return true; 
        }
        return false;
    }
    
};


    

    


#endif