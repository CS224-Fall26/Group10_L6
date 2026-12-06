#include "MedicalEmergency.hpp"
#include <iostream>
using namespace std;

// Medical uses array index 2 in Emergency::idCounters[3].
// Its counter is independent of the Fire and Flood counters.
// The counter increases only after DispatchCenter validates the report
// and creates this MedicalEmergency object.
MedicalEmergency::MedicalEmergency(const string& location,
                                   int severity, int injured, int critical)
    : Emergency(generateId("MD", 2), location, severity)
{
    injuredPeople = injured;
    criticalPatients = critical;
}

string MedicalEmergency::getType() const
{
    return "Medical";
}

// Display the details of a medical emergency
void MedicalEmergency::display() const
{
    cout << "[Medical] ID: " << getId() << endl;
    cout << "Location: " << getLocation() << endl;
    cout << "Severity: " << getSeverity() << endl;
    cout << "Priority: " << getPriority() << endl;
    cout << "Injured people: " << injuredPeople << endl;
    cout << "Critical patients: " << criticalPatients << endl;
    cout << "Status: " << getStatus() << endl;
    if (getStatus() == "ASSIGNED")
        cout << "Assigned Unit ID: " << getAssignedUnitId() << endl;
}
