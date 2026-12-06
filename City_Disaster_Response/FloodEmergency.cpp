#include "FloodEmergency.hpp"
#include <iostream>

using namespace std;

// Flood uses array index 1 in Emergency::idCounters[3].
// Its counter is separate from Fire and Medical counters.
// The counter increases only when DispatchCenter has accepted the report
// and creates this FloodEmergency object.
FloodEmergency::FloodEmergency(const string& location,
                               int severity, int waterLevelCm)
    : Emergency(generateId("FL", 1), location, severity)
{
    this->waterLevelCm = waterLevelCm;
}


// This function returns the type of our emergency
// We are overriding the function from the parent class

string FloodEmergency::getType() const
{
    return "Flood";
}


// This function displays the details of our flood emergency
// We use getters to access the private variables of Emergency

void FloodEmergency::display() const
{
    cout << "[Flood] ID: " << getId() << endl;

    cout << "Location: " << getLocation() << endl;

    cout << "Severity: " << getSeverity() << endl;
    cout << "Priority: " << getPriority() << endl;

    cout << "Water Level: " << waterLevelCm << " cm" << endl;


    // Now checking the status of this flood emergency

    if (getStatus() == "PENDING")
    {
        cout << "Status: Pending" << endl;
    }

    else if (getStatus() == "ASSIGNED")
    {
        cout << "Status: Assigned" << endl;

        // Showing which rescue unit is assigned to this flood
        cout << "Assigned Unit ID: " << getAssignedUnitId() << endl;
    }

    else if (getStatus() == "RESOLVED")
    {
        cout << "Status: Resolved" << endl;
    }
}
