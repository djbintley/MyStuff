#ifndef GAIT_H
#define GAIT_H

class Gait
{
public:

    float stepLength = 30;
    float stepHeight = 30;
    float cycleTime  = 4000; // ms

    float getPhase(unsigned long time, float offset);

    void getFootPosition(float phase, float& x, float& y);
};

#endif