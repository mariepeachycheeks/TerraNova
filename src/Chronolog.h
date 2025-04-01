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
    chrono::time_point<chrono::steady_clock> timeStart;

public:
    void defineInterval(unsigned int intervalMs)
    {
        interval = chrono::milliseconds(intervalMs);
        timeStart = chrono::steady_clock::now();
    }

    void changeTime()
    {
        timeStart = chrono::steady_clock::now();
    }

    bool hasElapsed()
    {
        cout << "hasElapsed() appelé !" << endl;
        auto now = std::chrono::steady_clock::now();

        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - timeStart);

        cout << "Temps écoulé : " << elapsed.count() << " ms, Intervalle : " << interval.count() << " ms" << endl;

        if (elapsed.count() >= interval.count())
        {
            timeStart = now;
            return true;
        }
        return false;
    }
};

#endif