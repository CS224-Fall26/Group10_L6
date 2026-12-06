#include "EmergencyHistory.hpp"
#include "Emergency.hpp"
#include <iostream>
using namespace std;

void EmergencyHistory::display(Emergency* const incidents[], int incidentCount) const
{
    int resolvedCount = 0;

    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i]->getStatus() == "RESOLVED")
        {
            incidents[i]->display();
            cout << "-----------------------------" << endl;
            resolvedCount++;
        }
    }

    if (resolvedCount == 0)
        cout << "No resolved emergencies." << endl;
}
