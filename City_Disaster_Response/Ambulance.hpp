#ifndef AMBULANCE_HPP
#define AMBULANCE_HPP

#include "RescueUnit.hpp"

using namespace std;


// This is our child class for Ambulances
// It inherits all the common information from RescueUnit
class Ambulance : public RescueUnit {

public:

    // Constructor to set the ID and name of ambulance
    Ambulance(int id, const string& name);


    // This tells us the type of rescue unit
    // We are overriding the parent class function
    string getType() const override;


    // This checks whether our ambulance can handle an emergency
    // It should only handle Medical emergencies
    bool canHandle(const Emergency& emergency) const override;


    // This displays the information of the ambulance
    void display() const override;

};

#endif
