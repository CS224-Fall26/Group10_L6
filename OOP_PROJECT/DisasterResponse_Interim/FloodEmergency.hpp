#ifndef FLOOD_EMERGENCY_HPP
#define FLOOD_EMERGENCY_HPP

#include "Emergency.hpp"

using namespace std;

class FloodEmergency : public Emergency
{
private:
    static int count;
    int waterLevelCm;

public:
    FloodEmergency(const string& location,
                   int severity, int waterLevelCm);

    string getType() const override;

    void display() const override;
};

#endif#ifndef FLOOD_EMERGENCY_HPP
#define FLOOD_EMERGENCY_HPP

#include "Emergency.hpp"

using namespace std;

class FloodEmergency : public Emergency
{
private:
    static int count;
    int waterLevelCm;

public:
    FloodEmergency(const string& location,
                   int severity, int waterLevelCm);

    string getType() const override;

    void display() const override;
};

#endif
