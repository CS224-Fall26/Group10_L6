#include "Emergency.hpp"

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

void Emergency::setAssignedUnitId(int unitId)
{
    assignedUnitId = unitId;
}

void Emergency::setSeverity(int newSeverity)
{
    if (newSeverity >= 1 && newSeverity <= 5)
        severity = newSeverity;
}

// Higher severity means higher priority
bool Emergency::operator<(const Emergency& other) const
{
    return getPriority() < other.getPriority();
}

// Generate standard emergency ID
string Emergency::generateId(string prefix, int number)
{
    if (number < 10)
        return prefix + "00" + to_string(number);

    if (number < 100)
        return prefix + "0" + to_string(number);

    return prefix + to_string(number);
}

int Emergency::getPriority() const
{
    return severity;
}
