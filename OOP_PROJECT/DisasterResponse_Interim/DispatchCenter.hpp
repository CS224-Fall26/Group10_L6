#ifndef DISPATCH_CENTER_HPP
#define DISPATCH_CENTER_HPP

#include <string>

using namespace std;

// Forward declarations
class Emergency;
class RescueUnit;

class DispatchCenter
{
private:

    // Arrays to store emergencies and rescue units
    Emergency* incidents[30];
    RescueUnit* units[15];

    int incidentCount;
    int unitCount;

public:

    // Constructor and destructor
    DispatchCenter();
    ~DispatchCenter();

    // Prevent copying because center owns dynamic objects
    DispatchCenter(const DispatchCenter&) = delete;
    DispatchCenter& operator=(const DispatchCenter&) = delete;

    // Report emergencies
    bool reportFire(int id, const string& location,
                    int severity, int peopleTrapped);

    bool reportFlood(int id, const string& location,
                     int severity, int waterLevelCm);

    // Medical reporting
    bool reportMedical(int id, const string& location,
                       int severity, int injured, int critical);

    // Register rescue unit
    bool registerUnit(RescueUnit* unit);

    // Searching by ID and location
    Emergency* findIncident(int id) const;

    Emergency* findIncident(const string& location) const;

    // Manual dispatch
    bool dispatch(int incidentId, int unitId);

    // Update severity
    bool changeSeverity(int id, int severity);

    // Display records
    void viewEmergencies() const;
    void viewUnits() const;

    // Fakhar: filter emergencies
    void filterBySeverity(int level) const;

    // Qusai: resolve and automatically dispatch
    bool resolve(int id);

    bool autoDispatch();
};

#endif
