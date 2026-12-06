#ifndef EMERGENCY_HISTORY_HPP
#define EMERGENCY_HISTORY_HPP

class Emergency;

// Reads the emergency array and displays resolved cases.
// This class does not own or delete the emergency objects.
class EmergencyHistory
{
public:
    void display(Emergency* const incidents[], int incidentCount) const;
};

#endif
