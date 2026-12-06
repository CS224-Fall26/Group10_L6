#include "MedicalEmergency.hpp"
#include <iostream>

using namespace std;

// Calling parent constructors
MedicalEmergency::MedicalEmergency(int id,
                                   const string& location,
                                   int severity,
                                   int injured,
                                   int critical)
    : Emergency(id, location, severity)
{
    injuredPeople = injured;
    criticalPatients = critical;
}

// Returns emergency type
string MedicalEmergency::getType() const
{
    return "Medical";
}

// Display medical emergency details
void MedicalEmergency::display() const
{
    cout << "[Medical] ID: " << getId() << endl;
    cout << "Location: " << getLocation() << endl;
    cout << "Severity: " << getSeverity() << endl;
    cout << "Injured people: " << injuredPeople << endl;
    cout << "Critical patients: " << criticalPatients << endl;
    cout << "Status: " << getStatus() << endl;
}
