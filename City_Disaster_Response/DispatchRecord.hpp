#ifndef DISPATCH_RECORD_HPP
#define DISPATCH_RECORD_HPP

#include <string>
using namespace std;

// Stores the details of one dispatch operation.
class DispatchRecord
{
private:
    string emergencyId;
    int unitId;
    string status; // Assigned, Resolved, or Cancelled

public:
    DispatchRecord();
    DispatchRecord(const string& emergencyId, int unitId,
                   const string& status);

    string getEmergencyId() const;
    int getUnitId() const;
    string getStatus() const;

    void setStatus(const string& newStatus);
    void display() const;
};

#endif
