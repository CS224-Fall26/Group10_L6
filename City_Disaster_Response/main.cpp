
#include <iostream>
#include <string>
#include "DispatchCenter.hpp"
#include "Emergency.hpp"
#include "RescueUnit.hpp"
#include "FireTruck.hpp"
#include "RescueBoat.hpp"
#include "Ambulance.hpp"

using namespace std;


// Shows the fixed list of locations and returns the selected location..
string selectLocation()
{
    string locations[] = {
        "Johar", "Gulberg", "Saddar", "North Nazimabad",
        "New Karachi", "Gulshan", "Malir", "Korangi", "Clifton", "DHA"
    };

    for (int i = 0; i < 10; i++)
    {
        cout << i + 1 << ". " << locations[i] << endl;
    }

    int choice = 0;
    string wrong;

    do
    {
        cout << "Select location (1-10): ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin >> wrong;
            choice = 0;
        }

        if (choice < 1 || choice > 10)
        {
            cout << "Invalid input. Try again." << endl;
        }

    } while (choice < 1 || choice > 10);

    return locations[choice - 1];
}


int main()
{
    DispatchCenter center;

    int choice = -1;
    string wrong;

    do
    {
        cout << "\n===== CITY DISASTER RESPONSE SYSTEM =====" << endl;
        cout << "1. Report Emergency" << endl;
        cout << "2. Register Rescue Unit" << endl;
        cout << "3. View Records" << endl;
        cout << "4. Dispatch Rescue Unit" << endl;
        cout << "5. Search Emergency" << endl;
        cout << "6. Update Severity" << endl;
        cout << "7. Resolve Emergency" << endl;
        cout << "8. Auto Dispatch" << endl;
        cout << "9. History" << endl;
        cout << "10. Statistics" << endl;
        cout << "11. Filter by Severity" << endl;
        cout << "12. Cancel Dispatch" << endl;
        cout << "13. View Dispatch Records" << endl;
        cout << "0. Exit" << endl;


        // MAIN MENU INPUT
        do
        {
            cout << "Enter choice: ";

            if (!(cin >> choice))
            {
                cin.clear();
                cin >> wrong;
                choice = -1;
            }

            if (choice < 0 || choice > 13)
            {
                cout << "Invalid input. Try again." << endl;
            }

        } while (choice < 0 || choice > 13);


        // OPTION 1: REPORT EMERGENCY
        if (choice == 1)
        {
            int type = 0;

            cout << "\n1. Fire" << endl;
            cout << "2. Flood" << endl;
            cout << "3. Medical" << endl;

            do
            {
                cout << "Select emergency type: ";

                if (!(cin >> type))
                {
                    cin.clear();
                    cin >> wrong;
                    type = 0;
                }

                if (type < 1 || type > 3)
                {
                    cout << "Invalid input. Try again." << endl;
                }

            } while (type < 1 || type > 3);


            string location = selectLocation();

            int severity = 0;

            do
            {
                cout << "Enter severity (1-5): ";

                if (!(cin >> severity))
                {
                    cin.clear();
                    cin >> wrong;
                    severity = 0;
                }

                if (severity < 1 || severity > 5)
                {
                    cout << "Invalid severity. Try again." << endl;
                }

            } while (severity < 1 || severity > 5);


            bool success = false; //Success iniitial h hamare paas, islie h ke zahir krega, ke hamare paas woh cheez sahi se register hogyi h ya ni


            // FIRE EMERGENCY
            if (type == 1)
            {
                int trapped = -1;

                do
                {
                    cout << "Enter number of people trapped: ";

                    if (!(cin >> trapped))
                    {
                        cin.clear();
                        cin >> wrong;
                        trapped = -1;
                    }

                    if (trapped < 0)
                    {
                        cout << "Invalid number. Try again." << endl;
                    }

                } while (trapped < 0);

                success = center.reportFire(location, severity, trapped);
            }


            // FLOOD EMERGENCY
            else if (type == 2)
            {
                int water = -1;

                do
                {
                    cout << "Enter water level in cm: ";

                    if (!(cin >> water))
                    {
                        cin.clear();
                        cin >> wrong;
                        water = -1;
                    }

                    if (water < 0)
                    {
                        cout << "Invalid water level. Try again." << endl;
                    }

                } while (water < 0);

                success = center.reportFlood(location, severity, water);
            }


            // MEDICAL EMERGENCY
            else
            {
                int injured = -1;
                int critical = -1;

                do
                {
                    cout << "Enter number of injured people: ";

                    if (!(cin >> injured))
                    {
                        cin.clear();
                        cin >> wrong;
                        injured = -1;
                    }

                    if (injured < 0)
                    {
                        cout << "Invalid number. Try again." << endl;
                    }

                } while (injured < 0);


                do
                {
                    cout << "Enter number of critical patients: ";

                    if (!(cin >> critical))
                    {
                        cin.clear();
                        cin >> wrong;
                        critical = -1;
                    }

                    if (critical < 0 || critical > injured)
                    {
                        cout << "Critical patients cannot be more than injured people. Try again." << endl;
                    }

                } while (critical < 0 || critical > injured);

                success = center.reportMedical(location, severity, injured, critical);
            }


            if (success)
            {
                cout << "Emergency reported successfully." << endl;
            }
            else
            {
                cout << "Could not report emergency." << endl;
            }
        }


        // OPTION 2: REGISTER RESCUE UNIT
        else if (choice == 2)
        {
            int type = 0;

            cout << "\n1. Fire Truck" << endl;
            cout << "2. Rescue Boat" << endl;
            cout << "3. Ambulance" << endl;

            do
            {
                cout << "Select unit type: ";

                if (!(cin >> type))
                {
                    cin.clear();
                    cin >> wrong;
                    type = 0;
                }

                if (type < 1 || type > 3)
                {
                    cout << "Invalid input. Try again." << endl;
                }

            } while (type < 1 || type > 3);


            int id = 0;

            do
            {
                cout << "Enter unit ID: ";

                if (!(cin >> id))
                {
                    cin.clear();
                    cin >> wrong;
                    id = 0;
                }

                if (id <= 0 || center.findUnit(id) != nullptr)
                {
                    cout << "Invalid or already used ID. Try again." << endl;
                }

            } while (id <= 0 || center.findUnit(id) != nullptr);


            string name;

            do
            {
                cout << "Enter unit name (one word): ";
                cin >> name;

                if (name == "")
                {
                    cout << "Name cannot be empty. Try again." << endl;
                }

            } while (name == "");


            RescueUnit* unit = nullptr;

            if (type == 1)
            {
                unit = new FireTruck(id, name);
            }
            else if (type == 2)
            {
                unit = new RescueBoat(id, name);
            }
            else
            {
                unit = new Ambulance(id, name);
            }


            if (center.registerUnit(unit))
            {
                cout << "Rescue unit registered successfully." << endl;
            }
            else
            {
                delete unit;
                cout << "Registration failed." << endl;
            }
        }


        // OPTION 3: VIEW RECORDS
        else if (choice == 3)
        {
            cout << "\n----- EMERGENCIES -----" << endl;
            center.viewEmergencies();

            cout << "\n----- RESCUE UNITS -----" << endl;
            center.viewUnits();
        }


        // OPTION 4: MANUAL DISPATCH
        else if (choice == 4)
        {
            string id;
            Emergency* incident = nullptr;

            do
            {
                cout << "Enter pending emergency ID (0 to cancel): ";
                cin >> id;

                if (id == "0")
                {
                    break;
                }

                incident = center.findIncident(id);

                if (incident == nullptr)
                {
                    cout << "Emergency not found. Try again." << endl;
                }
                else if (incident->getStatus() != "PENDING")
                {
                    cout << "Emergency is not pending. Try again." << endl;
                }

            } while (incident == nullptr || incident->getStatus() != "PENDING");


            if (id != "0")
            {
                int unitId = 0;
                bool dispatched = false;

                do
                {
                    cout << "Enter rescue unit ID (0 to cancel): ";

                    if (!(cin >> unitId))
                    {
                        cin.clear();
                        cin >> wrong;
                        unitId = -1;
                    }

                    if (unitId == 0)
                    {
                        break;
                    }

                    if (unitId > 0)
                    {
                        dispatched = center.dispatch(id, unitId);
                    }

                    if (!dispatched && unitId != 0)
                    {
                        cout << "Unit not found, busy, or incompatible. Try again." << endl;
                    }

                } while (!dispatched);


                if (dispatched)
                {
                    cout << "Rescue unit dispatched successfully." << endl;
                }
            }
        }


        // OPTION 5: SEARCH EMERGENCY
        else if (choice == 5)
        {
            int type = 0;

            cout << "\n1. Search by ID" << endl;
            cout << "2. Search by Location" << endl;

            do
            {
                cout << "Select search type: ";

                if (!(cin >> type))
                {
                    cin.clear();
                    cin >> wrong;
                    type = 0;
                }

                if (type < 1 || type > 2)
                {
                    cout << "Invalid input. Try again." << endl;
                }

            } while (type < 1 || type > 2);


            if (type == 1)
            {
                string id;
                Emergency* result = nullptr;

                do
                {
                    cout << "Enter emergency ID (0 to cancel): ";
                    cin >> id;

                    if (id == "0")
                    {
                        break;
                    }

                    result = center.findIncident(id);

                    if (result == nullptr)
                    {
                        cout << "Emergency not found. Try again." << endl;
                    }

                } while (result == nullptr);


                if (id != "0")
                {
                    result->display();
                }
            }
            else
            {
                string location = selectLocation();
                center.findByLocation(location);
            }
        }


        // OPTION 6: UPDATE SEVERITY
        else if (choice == 6)
        {
            string id;
            Emergency* incident = nullptr;

            do
            {
                cout << "Enter pending emergency ID (0 to cancel): ";
                cin >> id;

                if (id == "0")
                {
                    break;
                }

                incident = center.findIncident(id);

                if (incident == nullptr)
                {
                    cout << "Emergency not found. Try again." << endl;
                }
                else if (incident->getStatus() != "PENDING")
                {
                    cout << "Only pending emergencies can be updated. Try again." << endl;
                }

            } while (incident == nullptr || incident->getStatus() != "PENDING");


            if (id != "0")
            {
                int severity = 0;

                do
                {
                    cout << "Enter new severity (1-5): ";

                    if (!(cin >> severity))
                    {
                        cin.clear();
                        cin >> wrong;
                        severity = 0;
                    }

                    if (severity < 1 || severity > 5)
                    {
                        cout << "Invalid severity. Try again." << endl;
                    }

                } while (severity < 1 || severity > 5);


                if (center.changeSeverity(id, severity))
                {
                    cout << "Severity updated successfully." << endl;
                }
                else
                {
                    cout << "Severity update failed." << endl;
                }
            }
        }


        // OPTION 7: RESOLVE EMERGENCY
        else if (choice == 7)
        {
            string id;
            Emergency* incident = nullptr;

            do
            {
                cout << "Enter assigned emergency ID (0 to cancel): ";
                cin >> id;

                if (id == "0")
                {
                    break;
                }

                incident = center.findIncident(id);

                if (incident == nullptr)
                {
                    cout << "Emergency not found. Try again." << endl;
                }
                else if (incident->getStatus() != "ASSIGNED")
                {
                    cout << "Emergency is not assigned. Try again." << endl;
                }

            } while (incident == nullptr || incident->getStatus() != "ASSIGNED");


            if (id != "0")
            {
                if (center.resolve(id))
                {
                    cout << "Emergency resolved successfully." << endl;
                }
                else
                {
                    cout << "Resolution failed." << endl;
                }
            }
        }


        // OPTION 8: AUTOMATIC DISPATCH
        else if (choice == 8)
        {
            center.autoDispatch();
        }


        // OPTION 9: VIEW HISTORY
        else if (choice == 9)
        {
            center.viewHistory();
        }


        // OPTION 10: VIEW STATISTICS
        else if (choice == 10)
        {
            center.viewStatistics();
        }


        // OPTION 11: FILTER BY SEVERITY
        else if (choice == 11)
        {
            int level = 0;

            do
            {
                cout << "Enter minimum severity (1-5): ";

                if (!(cin >> level))
                {
                    cin.clear();
                    cin >> wrong;
                    level = 0;
                }

                if (level < 1 || level > 5)
                {
                    cout << "Invalid severity. Try again." << endl;
                }

            } while (level < 1 || level > 5);

            center.filterBySeverity(level);
        }


        // OPTION 12: CANCEL DISPATCH
        else if (choice == 12)
        {
            string id;
            Emergency* incident = nullptr;

            do
            {
                cout << "Enter assigned emergency ID (0 to cancel): ";
                cin >> id;

                if (id == "0")
                {
                    break;
                }

                incident = center.findIncident(id);

                if (incident == nullptr)
                {
                    cout << "Emergency not found. Try again." << endl;
                }
                else if (incident->getStatus() != "ASSIGNED")
                {
                    cout << "Emergency is not assigned. Try again." << endl;
                }

            } while (incident == nullptr || incident->getStatus() != "ASSIGNED");


            if (id != "0")
            {
                if (center.cancelDispatch(id))
                {
                    cout << "Dispatch cancelled. Unit is available again." << endl;
                }
                else
                {
                    cout << "Cancellation failed." << endl;
                }
            }
        }


        // OPTION 13: VIEW DISPATCH RECORDS
        else if (choice == 13)
        {
            center.viewDispatchRecords();
        }

    } while (choice != 0);


    cout << "Exiting City Disaster Response System." << endl;

    return 0;
}
