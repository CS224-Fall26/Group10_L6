
#include "DispatchCenter.hpp"
#include "Emergency.hpp"
#include "FireEmergency.hpp"
#include "FloodEmergency.hpp"
#include "MedicalEmergency.hpp"
#include "RescueUnit.hpp"
#include <iostream>

using namespace std;


// Constructorr
DispatchCenter::DispatchCenter()
{
    incidentCount = 0;
    unitCount = 0;
    dispatchRecordCount = 0;

    for (int i = 0; i < 30; i++)
    {
        incidents[i] = nullptr;
    }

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


// Report Fire Emergency
bool DispatchCenter::reportFire(const string& location,
                                int severity,
                                int peopleTrapped)
{
    if (incidentCount >= 30)
    {
        return false;
    }

    if (location.empty() || severity < 1 ||
        severity > 5 || peopleTrapped < 0)
    {
        return false;
    }

    incidents[incidentCount] = new FireEmergency(
        location, severity, peopleTrapped);

    cout << "Generated ID: "
         << incidents[incidentCount]->getId() << endl;

    incidentCount++;

    return true;
}


// Report Flood Emergency
bool DispatchCenter::reportFlood(const string& location,
                                 int severity,
                                 int waterLevelCm)
{
    if (incidentCount >= 30)
    {
        return false;
    }

    if (location.empty() || severity < 1 ||
        severity > 5 || waterLevelCm < 0)
    {
        return false;
    }

    incidents[incidentCount] = new FloodEmergency(
        location, severity, waterLevelCm);

    cout << "Generated ID: "
         << incidents[incidentCount]->getId() << endl;

    incidentCount++;

    return true;
}


// Report Medical Emergency
bool DispatchCenter::reportMedical(const string& location,
                                   int severity,
                                   int injured,
                                   int critical)
{
    if (incidentCount >= 30)
    {
        return false;
    }

    if (location.empty() || severity < 1 ||
        severity > 5 || injured < 0 ||
        critical < 0 || critical > injured)
    {
        return false;
    }

    incidents[incidentCount] = new MedicalEmergency(
        location, severity, injured, critical);

    cout << "Generated ID: "
         << incidents[incidentCount]->getId() << endl;

    incidentCount++;

    return true;
}


// Register Rescue Unit
bool DispatchCenter::registerUnit(RescueUnit* unit)
{
    if (unit == nullptr || unitCount >= 15)
    {
        return false;
    }

    if (unit->getId() <= 0 || unit->getName().empty())
    {
        return false;
    }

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


// Find Emergency by ID
Emergency* DispatchCenter::findIncident(
    const string& id) const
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


// Find Rescue Unit by ID
RescueUnit* DispatchCenter::findUnit(int id) const
{
    for (int i = 0; i < unitCount; i++)
    {
        if (units[i]->getId() == id)
        {
            return units[i];
        }
    }

    return nullptr;
}


// Find Emergency by Location
void DispatchCenter::findByLocation(
    const string& location) const
{
    int matches = 0;

    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i]->getLocation() == location)
        {
            incidents[i]->display();

            matches++;
        }
    }

    if (matches == 0)
    {
        cout << "No emergencies found." << endl;
    }
}


// Manual Dispatch
bool DispatchCenter::dispatch(
    const string& incidentId, int unitId)
{
    if (dispatchRecordCount >= 100)
    {
        return false;
    }

    Emergency* incident = findIncident(incidentId);

    if (incident == nullptr)
    {
        return false;
    }

    if (incident->getStatus() != "PENDING")
    {
        return false;
    }

    for (int i = 0; i < unitCount; i++)
    {
        if (units[i]->getId() == unitId)
        {
            if (!units[i]->isAvailable())
            {
                return false;
            }

            if (!units[i]->canHandle(*incident))
            {
                return false;
            }

            // Assign unit ID to emergency
            incident->setAssignedUnitId(unitId);

            // Change emergency status
            incident->setStatus("ASSIGNED");

            // Make rescue unit busy
            units[i]->setAvailability(false);

            // Store emergency ID in rescue unit
            units[i]->setAssignedEmergencyId(incidentId);

            // Create dispatch record
            dispatchRecords[dispatchRecordCount] =
                DispatchRecord(incidentId, unitId, "Assigned");

            dispatchRecordCount++;

            return true;
        }
    }

    return false;
}


// Display All Emergencies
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


// Display All Rescue Units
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


// Change Severity
bool DispatchCenter::changeSeverity(
    const string& id, int severity)
{
    Emergency* incident = findIncident(id);

    if (incident == nullptr)
    {
        return false;
    }

    if (severity < 1 || severity > 5)
    {
        return false;
    }

    if (incident->getStatus() != "PENDING")
    {
        return false;
    }

    incident->setSeverity(severity);

    return true;
}


// Filter Emergencies by Severity
void DispatchCenter::filterBySeverity(int level) const
{
    if (level < 1 || level > 5)
    {
        cout << "Invalid severity." << endl;
        return;
    }

    int matches = 0;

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


// Resolve Emergency
bool DispatchCenter::resolve(const string& id)
{
    Emergency* incident = findIncident(id);

    if (incident == nullptr)
    {
        return false;
    }

    if (incident->getStatus() != "ASSIGNED")
    {
        return false;
    }

    for (int i = 0; i < unitCount; i++)
    {
        if (units[i]->getId() ==
            incident->getAssignedUnitId() &&
            units[i]->getAssignedEmergencyId() == id)
        {
            // Make rescue unit available again
            units[i]->setAvailability(true);

            units[i]->setAssignedEmergencyId("");

            // Remove assigned unit from emergency
            incident->setAssignedUnitId(-1);

            // Mark emergency as resolved
            incident->setStatus("RESOLVED");

            updateDispatchRecord(
                id, units[i]->getId(), "Resolved");

            return true;
        }
    }

    return false;
}


// Compare Priority of Two Emergencies
bool DispatchCenter::hasHigherPriority(
    int firstIndex, int secondIndex) const
{
    // If both have the same severity,
    // the earlier reported emergency gets priority.

    if (incidents[firstIndex]->getSeverity() ==
        incidents[secondIndex]->getSeverity())
    {
        return firstIndex < secondIndex;
    }

    // Uses overloaded < operator
    return *incidents[secondIndex] <
           *incidents[firstIndex];
}


// Insert Emergency into Priority Queue
// SIMPLIFIED VERSION
void DispatchCenter::enqueuePriority(
    int priorityQueue[],
    int& queueSize,
    int incidentIndex) const
{
    priorityQueue[queueSize] = incidentIndex;

    queueSize++;
}


// Remove Highest Priority Emergency
// SIMPLIFIED VERSION
int DispatchCenter::dequeuePriority(
    int priorityQueue[],
    int& queueSize) const
{
    // Initially assume the first element
    // has the highest priority.

    int highest = 0;

    // Search for the highest priority emergency.
    for (int i = 1; i < queueSize; i++)
    {
        if (hasHigherPriority(
            priorityQueue[i],
            priorityQueue[highest]))
        {
            highest = i;
        }
    }

    // Store the emergency index before removing it.
    int result = priorityQueue[highest];

    // Shift remaining elements towards the left.
    for (int i = highest; i < queueSize - 1; i++)
    {
        priorityQueue[i] = priorityQueue[i + 1];
    }

    // Reduce the number of elements.
    queueSize--;

    // Return the highest priority emergency index.
    return result;
}


// Automatic Dispatch
void DispatchCenter::autoDispatch()
{
    int priorityQueue[30];

    int queueSize = 0;

    int total = 0;

    // Insert all pending emergencies.
    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i]->getStatus() == "PENDING")
        {
            enqueuePriority(priorityQueue, queueSize, i);
        }
    }

    // Process emergencies until the queue is empty.
    while (queueSize > 0)
    {
        // Get emergency with the highest priority.
        int incidentIndex =
            dequeuePriority(priorityQueue, queueSize);

        // -1 means no suitable unit has been found.
        int selectedUnit = -1;

        // Search for an available compatible unit.
        for (int j = 0; j < unitCount; j++)
        {
            if (units[j]->isAvailable() &&
                units[j]->canHandle(*incidents[incidentIndex]))
            {
                selectedUnit = j;

                break;
            }
        }

        // Dispatch only if a suitable unit was found.
        if (selectedUnit != -1)
        {
            string emergencyId =
                incidents[incidentIndex]->getId();

            int unitId =
                units[selectedUnit]->getId();

            if (dispatch(emergencyId, unitId))
            {
                cout << "Assigned " << emergencyId
                     << " to unit " << unitId << endl;

                total++;
            }
        }
    }

    cout << "Automatically dispatched: "
         << total << endl;
}


// Update Dispatch Record
void DispatchCenter::updateDispatchRecord(
    const string& emergencyId,
    int unitId,
    const string& newStatus)
{
    for (int i = dispatchRecordCount - 1; i >= 0; i--)
    {
        if (dispatchRecords[i].getEmergencyId() == emergencyId &&
            dispatchRecords[i].getUnitId() == unitId &&
            dispatchRecords[i].getStatus() == "Assigned")
        {
            dispatchRecords[i].setStatus(newStatus);

            return;
        }
    }
}


// View Emergency History
void DispatchCenter::viewHistory() const
{
    emergencyHistory.display(incidents, incidentCount);
}


// View City Statistics
void DispatchCenter::viewStatistics() const
{
    cityStatistics.display(
        incidents, incidentCount, units, unitCount);
}


// Cancel Dispatch
bool DispatchCenter::cancelDispatch(const string& id)
{
    Emergency* incident = findIncident(id);

    if (incident == nullptr)
    {
        return false;
    }

    if (incident->getStatus() != "ASSIGNED")
    {
        return false;
    }

    for (int i = 0; i < unitCount; i++)
    {
        if (units[i]->getId() ==
            incident->getAssignedUnitId() &&
            units[i]->getAssignedEmergencyId() == id)
        {
            int unitId = units[i]->getId();

            // Make rescue unit available.
            units[i]->setAvailability(true);

            units[i]->setAssignedEmergencyId("");

            // Remove assigned unit.
            incident->setAssignedUnitId(-1);

            // Return emergency to pending.
            incident->setStatus("PENDING");

            updateDispatchRecord(
                id, unitId, "Cancelled");

            return true;
        }
    }

    return false;
}


// Display Dispatch Records
void DispatchCenter::viewDispatchRecords() const
{
    if (dispatchRecordCount == 0)
    {
        cout << "No dispatch records available." << endl;

        return;
    }

    cout << "\n===== DISPATCH RECORDS =====" << endl;

    for (int i = 0; i < dispatchRecordCount; i++)
    {
        dispatchRecords[i].display();
    }
}
