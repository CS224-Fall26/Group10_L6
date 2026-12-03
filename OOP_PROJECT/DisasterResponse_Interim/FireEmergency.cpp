#include "FireEmergency.hpp"
#include <iostream>

using namespace std;

// Initialize the static counter
int FireEmergency::count = 0;

FireEmergency::FireEmergency(const string& location,
                             int severity, int peopleTrapped)
    : Emergency(generateId("FR", ++count), location, severity)
{
    this->peopleTrapped = peopleTrapped;
}

string FireEmergency::getType() const
{
    return "Fire";
}

void FireEmergency::display() const
{
    cout << "\n[Fire] ID: " << getId() << endl;
    cout << "Location: " << getLocation() << endl;
    cout << "Severity: " << getSeverity() << endl;
    cout << "Priority: " << getPriority() << endl;
    cout << "People Trapped: " << peopleTrapped << endl;
    cout << "Status: " << getStatus() << endl;

    if (getStatus() == "ASSIGNED")
        cout << "Assigned Unit ID: "
             << getAssignedUnitId() << endl;
}
