#ifndef MEDICAL_EMERGENCY_HPP
#define MEDICAL_EMERGENCY_HPP

#include "Emergency.hpp"

using namespace std;

class MedicalEmergency : public Emergency
{
private:

    int injuredPeople;
    int criticalPatients;

public:

    // Constructor
    MedicalEmergency(int id, const string& location,
                     int severity, int injured, int critical);

    string getType() const override;

    void display() const override;
};

#endif
