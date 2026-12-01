#include <iostream>
#include <string>

#include "InputValidator.h"
#include "MaintenanceRecord.h"
#include "MaintenanceTracker.h"

void showWelcome();
void showMenu();
void showModulesUsed();
void addMaintenanceRecord(MaintenanceTracker& tracker);

int main()
{
    showWelcome();

    MaintenanceTracker tracker("data/maintenance.txt");

    if (tracker.loadFromFile())
    {
        std::cout << "Loaded " << tracker.getRecordCount()
                  << " maintenance record(s) from data/maintenance.txt.\n";
    }
    else
    {
        std::cout << "No data file found. Loading sample records.\n";
        tracker.seedDefaultData();
        tracker.saveToFile();
    }

    int choice = 0;

    do
    {
        showMenu();
        choice = InputValidator::getIntInRange("Select an option: ", 1, 8);

        switch (choice)
        {
            case 1:
                tracker.displayAll();
                break;

            case 2:
            {
                const int id = InputValidator::getIntInRange(
                    "Enter maintenance ID (1-999999): ",
                    1,
                    999999
                );
                tracker.searchAndDisplayById(id);
                break;
            }

            case 3:
            {
                const std::string keyword = InputValidator::getRequiredString(
                    "Enter vehicle or service keyword: ",
                    50
                );
                tracker.searchByKeyword(keyword);
                break;
            }

            case 4:
                addMaintenanceRecord(tracker);
                break;

            case 5:
            {
                const int id = InputValidator::getIntInRange(
                    "Enter maintenance ID to update: ",
                    1,
                    999999
                );
                const int mileage = InputValidator::getIntInRange(
                    "Enter current vehicle mileage: ",
                    0,
                    1000000
                );

                if (tracker.updateCurrentMileage(id, mileage))
                {
                    std::cout << "Current mileage updated successfully.\n";
                }
                else
                {
                    std::cout << "No maintenance record found with that ID.\n";
                }
                break;
            }

            case 6:
                if (tracker.saveToFile())
                {
                    std::cout << "Maintenance data saved successfully.\n";
                }
                else
                {
                    std::cout << "Unable to save maintenance data.\n";
                }
                break;

            case 7:
                showModulesUsed();
                break;

            case 8:
                tracker.saveToFile();
                std::cout << "\nSaving data and closing Vehicle Maintenance Tracker...\n";
                break;
        }

    } while (choice != 8);

    return 0;
}

void showWelcome()
{
    std::cout
        << "============================================================\n"
        << "        MODULE 13 - VEHICLE MAINTENANCE TRACKER\n"
        << "============================================================\n"
        << "C++ Careers & Build Your Mini Project\n"
        << "John Saldivar\n\n";
}

void showMenu()
{
    std::cout
        << "\n=============================================\n"
        << "                  MAIN MENU\n"
        << "=============================================\n"
        << "1. View Maintenance Records\n"
        << "2. Search by Maintenance ID\n"
        << "3. Search by Vehicle / Service\n"
        << "4. Add Maintenance Record\n"
        << "5. Update Current Mileage\n"
        << "6. Save Data\n"
        << "7. Show Course Modules Used\n"
        << "8. Exit\n";
}

void addMaintenanceRecord(MaintenanceTracker& tracker)
{
    int id;

    while (true)
    {
        id = InputValidator::getIntInRange(
            "Enter new maintenance ID (1-999999): ",
            1,
            999999
        );

        if (tracker.binarySearchById(id) == -1)
        {
            break;
        }

        std::cout << "That maintenance ID already exists. Try another ID.\n";
    }

    const std::string vehicle = InputValidator::getRequiredString(
        "Enter vehicle (example: 2017 Toyota Camry): ",
        50
    );

    const std::string service = InputValidator::getRequiredString(
        "Enter service name: ",
        50
    );

    const int serviceMileage = InputValidator::getIntInRange(
        "Mileage when service was completed: ",
        0,
        1000000
    );

    const int currentMileage = InputValidator::getIntInRange(
        "Current vehicle mileage: ",
        serviceMileage,
        1000000
    );

    const int interval = InputValidator::getIntInRange(
        "Service interval in miles (1-100000): ",
        1,
        100000
    );

    const MaintenanceRecord record(
        id,
        vehicle,
        service,
        serviceMileage,
        currentMileage,
        interval
    );

    if (tracker.addRecord(record))
    {
        std::cout << "Maintenance record added successfully.\n";
    }
    else
    {
        std::cout << "Unable to add maintenance record.\n";
    }
}

void showModulesUsed()
{
    std::cout
        << "\n============================================================\n"
        << "                 COURSE MODULES USED\n"
        << "============================================================\n"
        << "Module 02 - Menu, switch/case, loops, application flow\n"
        << "Module 03 - Variables, strings, cin/cout concepts\n"
        << "Module 05 - Functions, headers, multi-file organization\n"
        << "Module 06 - Classes, objects, encapsulation\n"
        << "Module 07 - Sorted records and binary search\n"
        << "Module 08 - Input validation and protected data entry\n"
        << "Midway   - File I/O and persistent text-file storage\n"
        << "Module 13 - Combined mini-project and original feature\n"
        << "\nOriginal feature: mileage-based maintenance status\n"
        << "(OK, DUE SOON, or OVERDUE).\n";
}
