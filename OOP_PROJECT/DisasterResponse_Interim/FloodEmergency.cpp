#include "FloodEmergency.hpp"
#include <iostream>

using namespace std;

int FloodEmergency::count = 0;

FloodEmergency::FloodEmergency(const string& location,
                               int severity, int waterLevelCm)
    : Emergency(generateId("FL", ++count), location, severity)
{
    this->waterLevelCm = waterLevelCm;
}

string FloodEmergency::getType() const
{
    return "Flood";
}

void FloodEmergency::display() const
{
    cout << "\n[Flood] ID: " << getId() << endl;
    cout << "Location: " << getLocation() << endl;
    cout << "Severity: " << getSeverity() << endl;
    cout << "Priority: " << getPriority() << endl;
    cout << "Water Level: " << waterLevelCm << " cm" << endl;
    cout << "Status: " << getStatus() << endl;

    if (getStatus() == "ASSIGNED")
        cout << "Assigned Unit ID: "
             << getAssignedUnitId() << endl;
}
