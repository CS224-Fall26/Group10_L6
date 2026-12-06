#ifndef EMERGENCY_HPP
#define EMERGENCY_HPP

#include <string>
using namespace std;

class Emergency {

private:
    string id;
    string location;
    int severity;
    string status;
    int assignedUnitId;

protected:
    static string generateId(string prefix, int number);

public:
    int getPriority() const;

    Emergency(const string& id, const string& location, int severity);

    virtual ~Emergency();

    string getId() const;
    const string& getLocation() const;
    int getSeverity() const;
    string getStatus() const;
    int getAssignedUnitId() const;

    void setStatus(string newStatus);
    void setSeverity(int newSeverity);
    void setAssignedUnitId(int unitId);

    // Compare the severity of two emergencies
    bool operator<(const Emergency& other) const;

    virtual string getType() const = 0;
    virtual void display() const = 0;
};

#endi
