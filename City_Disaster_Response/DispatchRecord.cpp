#include "DispatchRecord.hpp"
#include <iostream>
using namespace std;

DispatchRecord::DispatchRecord()
{
    emergencyId = "";
    unitId = -1;
    status = "";
}

DispatchRecord::DispatchRecord(const string& emergencyId, int unitId,
                               const string& status)
{
    this->emergencyId = emergencyId;
    this->unitId = unitId;
    this->status = status;
}

string DispatchRecord::getEmergencyId() const
{
    return emergencyId;
}

int DispatchRecord::getUnitId() const
{
    return unitId;
}

string DispatchRecord::getStatus() const
{
    return status;
}

void DispatchRecord::setStatus(const string& newStatus)
{
    status = newStatus;
}

void DispatchRecord::display() const
{
    cout << "Emergency ID: " << emergencyId << endl;
    cout << "Rescue Unit ID: " << unitId << endl;
    cout << "Dispatch Status: " << status << endl;
    cout << "-----------------------------" << endl;
}
