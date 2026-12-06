#ifndef EMERGENCY_HPP
#define EMERGENCY_HPP

#include <string>
using namespace std;

// Parent class for Fire, Flood and Medical emergencies
class Emergency {

private:
    string id;             // Unique ID of emergency
    string location;       // Location of emergency
    int severity;          // Severity level from 1 to 5
    string status;         // PENDING, ASSIGNED, RESOLVED
    int assignedUnitId;    // -1 if no unit is assigned

    // One shared array stores the next ID number for each emergency type.
    // Index 0 = Fire (FR), index 1 = Flood (FL), index 2 = Medical (MD).
    // Because this array is static, there is only ONE copy shared by all
    // Emergency objects. It does not restart for every new emergency object.
    static int idCounters[3];

protected:
    // Child constructors call this function to create their own type of ID.
    // It is static because an ID must be created before the object is complete.
    // typeIndex selects which counter in idCounters[] should be increased.
    static string generateId(const string& prefix, int typeIndex);

public:
    int getPriority() const;

    // Constructor
    Emergency(const string& id, const string& location, int severity);

    // Destructor
    virtual ~Emergency();   //Here virtual makes sure that child object is deleted

    // Getter functions
    string getId() const;
    const string& getLocation() const;
    int getSeverity() const;
    string getStatus() const;
    int getAssignedUnitId() const;

    // Setter functions
    void setStatus(string newStatus);
    void setSeverity(int newSeverity);
    void setAssignedUnitId(int unitId);

    // Compare the severity of two emergencies
    bool operator<(const Emergency& other) const;

    // Virtual functions
    virtual string getType() const = 0;
    virtual void display() const = 0;
};

#endif
