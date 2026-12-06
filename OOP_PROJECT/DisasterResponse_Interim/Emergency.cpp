#include "Emergency.hpp"
//123
using namespace std;

Emergency::Emergency(const string& id,
                     const string& location, int severity)
{
    this->id = id;
    this->location = location;
    this->severity = severity;

    status = "PENDING";
    assignedUnitId = -1;
}

Emergency::~Emergency()
{
}

// Adds zeros before the serial number
string Emergency::generateId(string prefix, int number)
{
    if (number < 10)
        return prefix + "00" + to_string(number);

    if (number < 100)
        return prefix + "0" + to_string(number);

    return prefix + to_string(number);
}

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

void Emergency::setStatus(string newStatus)
{
    status = newStatus;
}

void Emergency::setSeverity(int newSeverity)
{
    if (newSeverity >= 1 && newSeverity <= 5)
        severity = newSeverity;
}

void Emergency::setAssignedUnitId(int unitId)
{
    assignedUnitId = unitId;
}

// Higher severity means higher priority
int Emergency::getPriority() const
{
    return severity;
}

// Compare the priority of two emergencies
bool Emergency::operator<(const Emergency& other) const
{
    return getPriority() < other.getPriority();
}
