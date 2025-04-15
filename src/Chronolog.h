#ifndef _CHRONOLOG_H
#define _CHRONOLOG_H

#include <iostream>
#include <time.h>
#include <chrono>

class Chronolog
{
private:
    std::chrono::milliseconds interval = std::chrono::milliseconds(0);
    std::chrono::time_point<std::chrono::steady_clock> timeStart;
    clock_t timer;

public:
    Chronolog() : timeStart(std::chrono::steady_clock::now()) {timer = clock();}

    void defineInterval(unsigned int intervalMs)
    {
        interval = std::chrono::milliseconds(intervalMs);
        timeStart = std::chrono::steady_clock::now();

    }

    bool hasElapsed()
    {
        // std::cout << "I have elapced" << std::endl;
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - timeStart);

        if (elapsed >= interval)
        {
            // std::cout << "J'ai fini" << std::endl;
            timeStart = now;
            timer = clock();
;
            return true;
        }
        return false;
    }

    int getTimer()
    {
        return (int)((clock() - timer)/1000);
    }
};

#endif
