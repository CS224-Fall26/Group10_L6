#include "FireEmergency.hpp"
#include <iostream>

using namespace std;

// Fire does not need its own static counter. It uses array index 0
// in Emergency::idCounters[3]. The parent function increases that index.

// DispatchCenter checks capacity and input values BEFORE creating this object.
// Therefore, an invalid or rejected fire report never reaches this constructor
// and does not consume an FR number.
FireEmergency::FireEmergency(const string& location, int severity, int peopleTrapped)
    : Emergency(generateId("FR", 0), location, severity)
{
    this->peopleTrapped = peopleTrapped;
}


// This function returns the type of emergency
// We have overridden it from the Emergency parent class

string FireEmergency::getType() const
{
    return "Fire";
}


// This function displays the details of a fire emergency
// We use getters because variables in Emergency are private

void FireEmergency::display() const
{
    cout << "[Fire] ID: " << getId() << endl;
    cout << "Location: " << getLocation() << endl;
    cout << "Severity: " << getSeverity() << endl;
    cout << "Priority: " << getPriority() << endl;
    cout << "People Trapped: " << peopleTrapped << endl;


    // Now checking the current status of this emergency

    if (getStatus() == "PENDING")
    {
        cout << "Status: Pending" << endl;
    }

    else if (getStatus() == "ASSIGNED")
    {
        cout << "Status: Assigned" << endl;
        // Showing which rescue unit has been assigned
        cout << "Assigned Unit ID: " << getAssignedUnitId() << endl;
    }

    else if (getStatus() == "RESOLVED")
    {
        cout << "Status: Resolved" << endl;
    }
}
