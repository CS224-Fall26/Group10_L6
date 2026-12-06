#ifndef DISPATCH_CENTER_HPP
#define DISPATCH_CENTER_HPP

#include <string>
#include "DispatchRecord.hpp"
#include "EmergencyHistory.hpp"
#include "CityStatistics.hpp"
using namespace std;

class Emergency;
class RescueUnit;

// Manages emergency objects, rescue units, dispatches and dispatch history.
class DispatchCenter
{
private:
    Emergency* incidents[30];
    RescueUnit* units[15];
    DispatchRecord dispatchRecords[100];

    int incidentCount;
    int unitCount;
    int dispatchRecordCount;

    EmergencyHistory emergencyHistory;
    CityStatistics cityStatistics;

    // Priority queue helpers. The queue stores emergency array indexes.
    bool hasHigherPriority(int firstIndex, int secondIndex) const;
    void enqueuePriority(int priorityQueue[], int& queueSize,
                         int incidentIndex) const;
    int dequeuePriority(int priorityQueue[], int& queueSize) const;
    void updateDispatchRecord(const string& emergencyId, int unitId,
                              const string& newStatus);

public:
    DispatchCenter();
    ~DispatchCenter();

    DispatchCenter(const DispatchCenter&) = delete;
    DispatchCenter& operator=(const DispatchCenter&) = delete;

    bool reportFire(const string& location, int severity, int peopleTrapped);
    bool reportFlood(const string& location, int severity, int waterLevelCm);
    bool reportMedical(const string& location, int severity,
                       int injured, int critical);

    bool registerUnit(RescueUnit* unit);
    RescueUnit* findUnit(int id) const;
    Emergency* findIncident(const string& id) const;
    void findByLocation(const string& location) const;

    bool dispatch(const string& incidentId, int unitId);
    bool resolve(const string& id);
    bool cancelDispatch(const string& id);
    void autoDispatch();
    bool changeSeverity(const string& id, int severity);

    void filterBySeverity(int level) const;
    void viewEmergencies() const;
    void viewUnits() const;
    void viewHistory() const;
    void viewStatistics() const;
    void viewDispatchRecords() const;
};

#endif
