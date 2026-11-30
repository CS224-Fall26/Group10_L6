#include "Emergency.hpp"

using namespace std;

// Constructor
Emergency::Emergency(int id, const string& location, int severity)
{
    this->id = id;
    this->location = location;
    this->severity = severity;

    status = "PENDING";

    // No unit is assigned initially
    assignedUnitId = -1;
}

// Destructor
Emergency::~Emergency()
{
}

// Getter functions

int Emergency::getId() const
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

// Setter functions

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
    severity = newSeverity;
}

// Comparing two emergencies by their severity
bool Emergency::operator<(const Emergency& other) const
{
    return severity < other.severity;
}
