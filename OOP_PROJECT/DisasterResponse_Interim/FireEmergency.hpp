#ifndef FIRE_EMERGENCY_HPP
#define FIRE_EMERGENCY_HPP

#include "Emergency.hpp"

class FireEmergency : public Emergency
{
private:
    int peopleTrapped;

    // Shared counter for all fire emergencies
    static int count;

public:
    FireEmergency(const string& location,
                  int severity, int peopleTrapped);

    string getType() const override;

    void display() const override;
};

#endif
