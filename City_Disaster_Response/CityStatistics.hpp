#ifndef CITY_STATISTICS_HPP
#define CITY_STATISTICS_HPP

class Emergency;
class RescueUnit;

// Calculates totals using arrays owned by DispatchCenter.
// This class does not own or delete those objects.
class CityStatistics
{
public:
    void display(Emergency* const incidents[], int incidentCount,
                 RescueUnit* const units[], int unitCount) const;
};

#endif
