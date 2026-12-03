#ifndef FLOOD_EMERGENCY_HPP
#define FLOOD_EMERGENCY_HPP

#include "Emergency.hpp"

class FloodEmergency : public Emergency
{
private:
    int waterLevelCm;

    // Shared counter for all flood emergencies
    static int count;

public:
    FloodEmergency(const string& location,
                   int severity, int waterLevelCm);

    string getType() const override;

    void display() const override;
};

#endif
