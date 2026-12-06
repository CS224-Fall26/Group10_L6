#include "Ambulance.hpp"
#include "Emergency.hpp"
#include <iostream>

using namespace std;


// Constructor of our Ambulance class
// We are calling the RescueUnit parent constructor
// because id and name are already present there

Ambulance::Ambulance(int id, const string& name)
    : RescueUnit(id, name)
{
}


// This function returns the type of our rescue unit

string Ambulance::getType() const
{
    return "Ambulance";
}


// This function checks if our ambulance can handle an emergency
// Ambulances can only handle Medical emergencies

bool Ambulance::canHandle(const Emergency& emergency) const
{
    if (emergency.getType() == "Medical")
    {
        return true;
    }
    else
    {
        return false;
    }
}


// This function displays the details of our Ambulance

void Ambulance::display() const
{
    cout << "[Ambulance] ID: " << getId() << endl;

    cout << "Name: " << getName() << endl;


    // Checking if our ambulance is free or busy

    if (isAvailable())
    {
        cout << "Status: Available" << endl;
    }
    else
    {
        cout << "Status: Busy" << endl;

        // Showing which emergency our ambulance is handling
        cout << "Assigned Emergency ID: "
             << getAssignedEmergencyId() << endl;
    }
}
