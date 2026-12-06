#ifndef MEDICAL_EMERGENCY_HPP
#define MEDICAL_EMERGENCY_HPP
#include "Emergency.hpp"

// Medical IDs use index 2 of Emergency::idCounters[3].
class MedicalEmergency : public Emergency
{
private:
    // The shared ID counter array is defined once in the Emergency parent.
    int injuredPeople;
    int criticalPatients;
public:
    MedicalEmergency(const string& location, int severity,
                     int injured, int critical);
    string getType() const override;
    void display() const override;
};
#endif
