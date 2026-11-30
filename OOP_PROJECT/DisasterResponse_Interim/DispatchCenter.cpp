#include "DispatchCenter.hpp"
#include "Emergency.hpp"
#include "FireEmergency.hpp"
#include "FloodEmergency.hpp"
#include "MedicalEmergency.hpp"
#include "RescueUnit.hpp"

#include <iostream>

using namespace std;

// Constructor
DispatchCenter::DispatchCenter()
{
    incidentCount = 0;
    unitCount = 0;

    // Initially no emergencies
    for (int i = 0; i < 30; i++)
    {
        incidents[i] = nullptr;
    }

    // Initially no rescue units
    for (int i = 0; i < 15; i++)
    {
        units[i] = nullptr;
    }
}

// Destructor
DispatchCenter::~DispatchCenter()
{
    for (int i = 0; i < incidentCount; i++)
    {
        delete incidents[i];
    }

    for (int i = 0; i < unitCount; i++)
    {
        delete units[i];
    }
}


// Report fire emergency

bool DispatchCenter::reportFire(int id,
                                const string& location,
                                int severity,
                                int peopleTrapped)
{
    // Checking storage
    if (incidentCount >= 30)
    {
        return false;
    }

    // Checking entered information
    if (id <= 0 || location.empty() || severity < 1 ||
        severity > 5 || peopleTrapped < 0)
    {
        return false;
    }

    // Checking duplicate ID
    if (findIncident(id) != nullptr)
    {
        return false;
    }

    incidents[incidentCount] = new FireEmergency(
        id, location, severity, peopleTrapped);

    incidentCount++;

    return true;
}


// Report flood emergency

bool DispatchCenter::reportFlood(int id,
                                 const string& location,
                                 int severity,
                                 int waterLevelCm)
{
    if (incidentCount >= 30)
    {
        return false;
    }

    // Checking entered values
    if (id <= 0 || location.empty() || severity < 1 ||
        severity > 5 || waterLevelCm < 0)
    {
        return false;
    }

    if (findIncident(id) != nullptr)
    {
        return false;
    }

    incidents[incidentCount] = new FloodEmergency(
        id, location, severity, waterLevelCm);

    incidentCount++;

    return true;
}


// Fakhar: Report medical emergency

bool DispatchCenter::reportMedical(int id,
                                   const string& location,
                                   int severity,
                                   int injured,
                                   int critical)
{
    // Checking storage and values
    if (incidentCount >= 30 || id <= 0 ||
        location.empty() || severity < 1 ||
        severity > 5 || injured < 0 ||
        critical < 0 || critical > injured)
    {
        return false;
    }

    // Checking duplicate ID
    if (findIncident(id) != nullptr)
    {
        return false;
    }

    // Creating medical emergency object
    incidents[incidentCount] = new MedicalEmergency(
        id, location, severity, injured, critical);

    incidentCount++;

    return true;
}


// Register rescue unit

bool DispatchCenter::registerUnit(RescueUnit* unit)
{
    // Checking storage and pointer
    if (unit == nullptr || unitCount >= 15)
    {
        return false;
    }

    // Checking ID and name
    if (unit->getId() <= 0 || unit->getName().empty())
    {
        return false;
    }

    // Checking duplicate unit ID
    for (int i = 0; i < unitCount; i++)
    {
        if (units[i]->getId() == unit->getId())
        {
            return false;
        }
    }

    units[unitCount] = unit;

    unitCount++;

    return true;
}


// Searching emergency by ID

Emergency* DispatchCenter::findIncident(int id) const
{
    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i]->getId() == id)
        {
            return incidents[i];
        }
    }

    return nullptr;
}


// Searching emergency by location
// Function overloading

Emergency* DispatchCenter::findIncident(
    const string& location) const
{
    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i]->getLocation() == location)
        {
            return incidents[i];
        }
    }

    return nullptr;
}


// Manually dispatching rescue unit

bool DispatchCenter::dispatch(int incidentId, int unitId)
{
    Emergency* incident = findIncident(incidentId);

    // Checking if emergency exists
    if (incident == nullptr)
    {
        return false;
    }

    // Only pending emergencies can be dispatched
    if (incident->getStatus() != "PENDING")
    {
        return false;
    }

    // Finding rescue unit
    for (int i = 0; i < unitCount; i++)
    {
        if (units[i]->getId() == unitId)
        {
            // Checking availability
            if (!units[i]->isAvailable())
            {
                return false;
            }

            // Checking if unit can handle emergency
            if (!units[i]->canHandle(*incident))
            {
                return false;
            }

            // Assigning rescue unit to emergency
            incident->setAssignedUnitId(unitId);

            incident->setStatus("ASSIGNED");

            // Making rescue unit busy
            units[i]->setAvailability(false);

            units[i]->setAssignedEmergencyId(incidentId);

            return true;
        }
    }

    return false;
}


// Display all emergencies

void DispatchCenter::viewEmergencies() const
{
    if (incidentCount == 0)
    {
        cout << "No emergencies reported." << endl;
        return;
    }

    for (int i = 0; i < incidentCount; i++)
    {
        incidents[i]->display();
    }
}


// Display all rescue units

void DispatchCenter::viewUnits() const
{
    if (unitCount == 0)
    {
        cout << "No rescue units registered." << endl;
        return;
    }

    for (int i = 0; i < unitCount; i++)
    {
        units[i]->display();
    }
}


// Update severity

bool DispatchCenter::changeSeverity(int id, int severity)
{
    Emergency* incident = findIncident(id);

    if (incident == nullptr || severity < 1 || severity > 5)
    {
        return false;
    }

    // Only pending emergencies can be updated
    if (incident->getStatus() != "PENDING")
    {
        return false;
    }

    incident->setSeverity(severity);

    return true;
}


// Fakhar: Filter emergencies by severity

void DispatchCenter::filterBySeverity(int level) const
{
    if (level < 1 || level > 5)
    {
        cout << "Invalid severity." << endl;
        return;
    }

    int matches = 0;

    // Checking all pending emergencies
    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i]->getStatus() == "PENDING" &&
            incidents[i]->getSeverity() >= level)
        {
            incidents[i]->display();

            matches++;
        }
    }

    if (matches == 0)
    {
        cout << "No matching pending emergencies." << endl;
    }
}


// Qusai: Resolve emergency

bool DispatchCenter::resolve(int id)
{
    Emergency* incident = findIncident(id);

    // Checking if emergency exists and is assigned
    if (incident == nullptr ||
        incident->getStatus() != "ASSIGNED")
    {
        return false;
    }

    // Finding assigned rescue unit
    for (int i = 0; i < unitCount; i++)
    {
        if (units[i]->getId() == incident->getAssignedUnitId() &&
            units[i]->getAssignedEmergencyId() == id)
        {
            // Making rescue unit available again
            units[i]->setAvailability(true);

            units[i]->setAssignedEmergencyId(-1);

            // Removing assignment from emergency
            incident->setAssignedUnitId(-1);

            incident->setStatus("RESOLVED");

            return true;
        }
    }

    return false;
}


// Qusai: Automatic priority dispatch

bool DispatchCenter::autoDispatch()
{
    Emergency* best = nullptr;

    int unitId = -1;

    // Checking all emergencies
    for (int i = 0; i < incidentCount; i++)
    {
        // Skip emergencies which are not pending
        if (incidents[i]->getStatus() != "PENDING")
        {
            continue;
        }

        // Finding compatible rescue unit
        for (int j = 0; j < unitCount; j++)
        {
            if (units[j]->isAvailable() &&
                units[j]->canHandle(*incidents[i]))
            {
                // Comparing severity using overloaded operator
                if (best == nullptr || *best < *incidents[i])
                {
                    best = incidents[i];

                    unitId = units[j]->getId();
                }

                break;
            }
        }
    }

    // No suitable emergency found
    if (best == nullptr)
    {
        return false;
    }

    // Calling existing manual dispatch function
    return dispatch(best->getId(), unitId);
}
