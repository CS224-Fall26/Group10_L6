#ifndef RESCUE_UNIT_HPP
#define RESCUE_UNIT_HPP

#include <string>
using namespace std;

// We are declaring Emergency here because
// we will use it in the canHandle function
class Emergency;


// This is our parent class for all rescue units
class RescueUnit {

private:
    int id;             // Unique ID of rescue unit
    string name;        // Name of the rescue vehicle
    bool available;     // True if unit is free, false if busy

    string assignedEmergencyId; // ID of emergency assigned
                             // Empty string means no emergency assigned

public:

    // Constructor to set the rescue unit details
    RescueUnit(int id, const string& name);

    // Virtual destructor because we have child classes
    virtual ~RescueUnit();


    // Getter functions
    int getId() const;

    const string& getName() const;

    bool isAvailable() const;

    string getAssignedEmergencyId() const;


    // Setter functions
    void setAvailability(bool value);

    void setAssignedEmergencyId(string emergencyId);


    // Returns the type of rescue unit
    // Child classes will implement this function
    virtual string getType() const = 0;


    // Checks if the rescue unit can handle an emergency
    // FireTruck handles Fire, RescueBoat handles Flood, Ambulance handles Medical
    virtual bool canHandle(const Emergency& emergency) const = 0;


    // Displays details of the rescue unit
    virtual void display() const = 0;

};

#endif
