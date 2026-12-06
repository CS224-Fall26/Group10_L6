#include "FireEmergency.hpp"
#include <iostream>

using namespace std;

// Static counter for fire emergencies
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
    cout << "[Fire] ID: " << getId() << endl;
    cout << "Location: " << getLocation() << endl;
    cout << "Severity: " << getSeverity() << endl;
    cout << "Priority: " << getPriority() << endl;
    cout << "People Trapped: " << peopleTrapped << endl;

    if (getStatus() == "PENDING")
    {
        cout << "Status: Pending" << endl;
    }

    else if (getStatus() == "ASSIGNED")
    {
        cout << "Status: Assigned" << endl;

        cout << "Assigned Unit ID: "
             << getAssignedUnitId() << endl;
    }

    else if (getStatus() == "RESOLVED")
    {
        cout << "Status: Resolved" << endl;
    }
}
