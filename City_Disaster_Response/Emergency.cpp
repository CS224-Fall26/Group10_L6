#include "Emergency.hpp"

using namespace std;

// Definition of the one static ID counter array declared in Emergency.hpp.
// All three counters start at zero when the program starts.
// [0] counts Fire IDs, [1] counts Flood IDs, and [2] counts Medical IDs.
int Emergency::idCounters[3] = {0, 0, 0};


// This is the constructor of our Emergency class
Emergency::Emergency(const string& id, const string& location, int severity) //yaha pe const islie likh rhe h kein ,woh change ksrsktha h aur hm by reference pass krhe
{
    this->id = id;
    this->location = location;
    this->severity = severity;

    status = "PENDING";  // Initially no rescue unit is assigned
    assignedUnitId = -1;  // -1 means no unit is assigned yet
}


// Destructor of our Emergency class
// It is virtual in the header because we also have child classes
Emergency::~Emergency()
{
}


// These functions are used to get the private data

string Emergency::getId() const
{
    return id;
}

const string& Emergency::getLocation() const
{
    return location;
}

int Emergency::getSeverity() const
{
    return severity;
}

string Emergency::getStatus() const
{
    return status;
}

int Emergency::getAssignedUnitId() const
{
    return assignedUnitId;
}


// These functions are used to update some information

void Emergency::setStatus(string newStatus)
{
    status = newStatus;
}

void Emergency::setAssignedUnitId(int unitId)
{
    assignedUnitId = unitId;
}

// Change the severity of the emergency
void Emergency::setSeverity(int newSeverity)
{
    if (newSeverity >= 1 && newSeverity <= 5)
        severity = newSeverity;
}

// A higher severity means a higher priority
bool Emergency::operator<(const Emergency& other) const
{
    return getPriority() < other.getPriority();
}

// Generate the next ID for one emergency type using the shared 3-element array.
string Emergency::generateId(const string& prefix, int typeIndex)
{
    // Make sure the child class selected one of our three valid array positions.
    if (typeIndex < 0 || typeIndex >= 3)
        return "";

    // ++ increases ONLY the selected type's counter by one.
    // Example: typeIndex 0 changes idCounters[0] from 0 to 1 (FR001).
    // The other two counters stay unchanged.
    int number = ++idCounters[typeIndex];

    // Keep the numeric part three digits long: 1 becomes 001, 12 becomes 012.
    if (number < 10) return prefix + "00" + to_string(number);
    if (number < 100) return prefix + "0" + to_string(number);
    return prefix + to_string(number);
}

int Emergency::getPriority() const
{
    return severity;
}
