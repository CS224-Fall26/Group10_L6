#include <iostream>
#include <string>

#include "DispatchCenter.hpp"
#include "Emergency.hpp"
#include "RescueUnit.hpp"
#include "FireTruck.hpp"
#include "RescueBoat.hpp"

using namespace std;

int main()
{
    // Object to manage emergencies and rescue units
    DispatchCenter center;

    int choice = 0;

    // Main menu
    do
    {
        cout << "\n===== CITY DISASTER RESPONSE SYSTEM =====" << endl;

        cout << "1. Report Emergency" << endl;
        cout << "2. Register Rescue Unit" << endl;
        cout << "3. View Records" << endl;
        cout << "4. Dispatch Rescue Unit" << endl;
        cout << "5. Search Emergency" << endl;
        cout << "6. Update Emergency Severity" << endl;
        cout << "7. Resolve Emergency" << endl;
        cout << "8. Automatic Priority Dispatch" << endl;
        cout << "11. Filter by Severity" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;


        // OPTION 1: Report Emergency

        if (choice == 1)
        {
            int type = 0;
            int id = 0;
            int severity = 0;

            string location;

            cout << "\n1. Fire" << endl;
            cout << "2. Flood" << endl;
            cout << "3. Medical" << endl;

            cout << "Enter emergency type: ";
            cin >> type;

            // Checking emergency type
            if (type != 1 && type != 2 && type != 3)
            {
                cout << "Invalid emergency type." << endl;
                continue;
            }

            cout << "Enter Emergency ID: ";
            cin >> id;

            cout << "Enter Location: ";
            cin >> ws;
            getline(cin, location);

            cout << "Enter Severity (1-5): ";
            cin >> severity;


            // Reporting fire emergency

            if (type == 1)
            {
                int trapped = 0;

                cout << "Number of people trapped: ";
                cin >> trapped;

                if (center.reportFire(id, location,
                                      severity, trapped))
                {
                    cout << "Emergency reported successfully." << endl;
                }
                else
                {
                    cout << "Could not report emergency." << endl;
                }
            }


            // Reporting flood emergency

            else if (type == 2)
            {
                int water = 0;

                cout << "Water level in cm: ";
                cin >> water;

                if (center.reportFlood(id, location,
                                       severity, water))
                {
                    cout << "Emergency reported successfully." << endl;
                }
                else
                {
                    cout << "Could not report emergency." << endl;
                }
            }


            // Reporting medical emergency

            else
            {
                int injured = 0;
                int critical = 0;

                cout << "Number of injured people: ";
                cin >> injured;

                cout << "Number of critical patients: ";
                cin >> critical;

                if (center.reportMedical(id, location,
                                         severity, injured, critical))
                {
                    cout << "Medical emergency reported successfully." << endl;
                }
                else
                {
                    cout << "Could not report medical emergency." << endl;
                }
            }
        }



        // OPTION 2: Register Rescue Unit

        else if (choice == 2)
        {
            int type = 0;
            int id = 0;

            string name;

            cout << "\n1. Fire Truck" << endl;
            cout << "2. Rescue Boat" << endl;

            cout << "Enter rescue unit type: ";
            cin >> type;

            if (type != 1 && type != 2)
            {
                cout << "Invalid rescue unit type." << endl;
                continue;
            }

            cout << "Enter Unit ID: ";
            cin >> id;

            cout << "Enter Unit Name: ";
            cin >> ws;
            getline(cin, name);

            // Parent class pointer
            RescueUnit* unit = nullptr;

            // Creating selected rescue unit
            if (type == 1)
            {
                unit = new FireTruck(id, name);
            }
            else
            {
                unit = new RescueBoat(id, name);
            }

            // Registering rescue unit
            if (center.registerUnit(unit))
            {
                cout << "Rescue unit registered successfully." << endl;
            }
            else
            {
                // Delete object if registration fails
                delete unit;

                cout << "Could not register rescue unit." << endl;
                cout << "Check ID, name or storage limit." << endl;
            }
        }



        // OPTION 3: View Records

        else if (choice == 3)
        {
            cout << "\n----- EMERGENCIES -----" << endl;

            center.viewEmergencies();

            cout << "\n----- RESCUE UNITS -----" << endl;

            center.viewUnits();
        }



        // OPTION 4: Manual Dispatch

        else if (choice == 4)
        {
            int incidentId = 0;
            int unitId = 0;

            cout << "Enter Emergency ID: ";
            cin >> incidentId;

            cout << "Enter Rescue Unit ID: ";
            cin >> unitId;

            // Checking availability and compatibility
            if (center.dispatch(incidentId, unitId))
            {
                cout << "Rescue unit dispatched successfully." << endl;
            }
            else
            {
                cout << "Dispatch failed." << endl;
                cout << "Check IDs, availability or unit type." << endl;
            }
        }



        // OPTION 5: Search Emergency

        else if (choice == 5)
        {
            int searchType = 0;

            cout << "\n1. Search by ID" << endl;
            cout << "2. Search by Location" << endl;

            cout << "Enter search type: ";
            cin >> searchType;

            // Pointer to store searched emergency
            Emergency* result = nullptr;

            if (searchType == 1)
            {
                int id = 0;

                cout << "Enter Emergency ID: ";
                cin >> id;

                result = center.findIncident(id);
            }

            else if (searchType == 2)
            {
                string location;

                cout << "Enter Location: ";
                cin >> ws;
                getline(cin, location);

                result = center.findIncident(location);
            }

            else
            {
                cout << "Invalid search choice." << endl;
                continue;
            }

            // Checking if emergency was found
            if (result == nullptr)
            {
                cout << "Emergency not found." << endl;
            }
            else
            {
                result->display();
            }
        }



        // OPTION 6: Update Emergency Severity

        else if (choice == 6)
        {
            int id = 0;
            int severity = 0;

            cout << "Enter Emergency ID: ";
            cin >> id;

            cout << "Enter new severity (1-5): ";
            cin >> severity;

            if (center.changeSeverity(id, severity))
            {
                cout << "Severity updated successfully." << endl;
            }
            else
            {
                cout << "Update failed." << endl;
                cout << "Check ID, severity or status." << endl;
            }
        }



        // OPTION 7: Resolve Emergency

        else if (choice == 7)
        {
            int id = 0;

            cout << "Enter Emergency ID: ";
            cin >> id;

            // Resolve emergency and release its unit
            if (center.resolve(id))
            {
                cout << "Emergency resolved." << endl;
                cout << "Rescue unit released." << endl;
            }
            else
            {
                cout << "Could not resolve emergency." << endl;
            }
        }



        // OPTION 8: Automatic Priority Dispatch

        else if (choice == 8)
        {
            // Automatically select emergency and rescue unit
            if (center.autoDispatch())
            {
                cout << "Automatic dispatch successful." << endl;
            }
            else
            {
                cout << "No pending emergency with a compatible free unit." << endl;
            }
        }



        // OPTION 11: Filter by Severity

        else if (choice == 11)
        {
            int level = 0;

            cout << "Enter minimum severity (1-5): ";
            cin >> level;

            center.filterBySeverity(level);
        }



        // Invalid menu choice

        else if (choice != 0)
        {
            cout << "Invalid menu choice." << endl;
        }

    } while (choice != 0 && cin);

    cout << "Program closed." << endl;

    return 0;
}
