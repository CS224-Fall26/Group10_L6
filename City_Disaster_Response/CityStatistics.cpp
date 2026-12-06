#include "CityStatistics.hpp"
#include "Emergency.hpp"
#include "RescueUnit.hpp"
#include <iostream>
using namespace std;

void CityStatistics::display(Emergency* const incidents[], int incidentCount,
                             RescueUnit* const units[], int unitCount) const
{
    int pending = 0;
    int assigned = 0;
    int resolved = 0;
    int availableUnits = 0;

    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i]->getStatus() == "PENDING")
            pending++;
        else if (incidents[i]->getStatus() == "ASSIGNED")
            assigned++;
        else if (incidents[i]->getStatus() == "RESOLVED")
            resolved++;
    }

    for (int i = 0; i < unitCount; i++)
    {
        if (units[i]->isAvailable())
            availableUnits++;
    }

    cout << "\n===== CITY STATISTICS =====" << endl;
    cout << "Total Emergencies: " << incidentCount << endl;
    cout << "Pending: " << pending << endl;
    cout << "Assigned: " << assigned << endl;
    cout << "Resolved: " << resolved << endl;
    cout << "Total Rescue Units: " << unitCount << endl;
    cout << "Available Rescue Units: " << availableUnits << endl;
}
