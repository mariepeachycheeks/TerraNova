#ifndef _CHRONOLOG_H
#define _CHRONOLOG_H

#include <iostream>
#include <chrono>

class Chronolog
{
private:
    std::chrono::milliseconds interval{0}; // Initialize interval to 0
    std::chrono::time_point<std::chrono::steady_clock> timeStart;

public:
    Chronolog() : timeStart(std::chrono::steady_clock::now()) {}

    void defineInterval(unsigned int intervalMs)
    {
        interval = std::chrono::milliseconds(intervalMs);
        timeStart = std::chrono::steady_clock::now();
    }

    bool hasElapsed()
    {
        std::cout << "hasElapsed() appelé !" << std::endl;
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - timeStart);

        std::cout << "Temps écoulé : " << elapsed.count() << " ms, Intervalle : " << interval.count() << " ms" << std::endl;

        if (elapsed >= interval)
        {
            timeStart = now;
            return true;
        }
        return false;
    }
};

#endif
