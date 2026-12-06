#ifndef FIRE_EMERGENCY_HPP
#define FIRE_EMERGENCY_HPP

#include "Emergency.hpp


using namespace std;

class FireEmergency : public Emergency
{
private:
    static int count;
    int peopleTrapped;

public:
    FireEmergency(const string& location,
                  int severity, int peopleTrapped);

    string getType() const override;

    void display() const override;
};

#endif
