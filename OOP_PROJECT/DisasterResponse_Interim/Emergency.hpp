#ifndef EMERGENCY_HPP
#define EMERGENCY_HPP

#include <string>

using namespace std;

// Parent class for all emergencies
class Emergency
{
private:

    int id;
    string location;
    int severity;
    string status;
    int assignedUnitId;

public:

    // Constructor
    Emergency(int id, const string& location, int severity);

    // Virtual destructor
    virtual ~Emergency();

    // Getters
    int getId() const;
    const string& getLocation() const;
    int getSeverity() const;
    string getStatus() const;
    int getAssignedUnitId() const;

    // Setters
    void setStatus(string newStatus);
    void setSeverity(int newSeverity);
    void setAssignedUnitId(int unitId);

    // Comparing emergencies according to severity
    bool operator<(const Emergency& other) const;

    // Pure virtual functions
    virtual string getType() const = 0;
    virtual void display() const = 0;
};

#endif
