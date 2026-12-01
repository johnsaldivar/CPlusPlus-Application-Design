#include "MaintenanceTracker.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

MaintenanceTracker::MaintenanceTracker(const std::string& dataFile)
    : dataFile(dataFile)
{
}

bool MaintenanceTracker::loadFromFile()
{
    std::ifstream input(dataFile);
    if (!input)
    {
        return false;
    }

    records.clear();
    std::string line;

    while (std::getline(input, line))
    {
        if (line.empty())
        {
            continue;
        }

        std::stringstream parser(line);
        std::string idText;
        std::string vehicle;
        std::string service;
        std::string serviceMileageText;
        std::string currentMileageText;
        std::string intervalText;

        if (!std::getline(parser, idText, '|') ||
            !std::getline(parser, vehicle, '|') ||
            !std::getline(parser, service, '|') ||
            !std::getline(parser, serviceMileageText, '|') ||
            !std::getline(parser, currentMileageText, '|') ||
            !std::getline(parser, intervalText))
        {
            continue;
        }

        try
        {
            records.emplace_back(
                std::stoi(idText),
                vehicle,
                service,
                std::stoi(serviceMileageText),
                std::stoi(currentMileageText),
                std::stoi(intervalText)
            );
        }
        catch (...)
        {
            // Skip malformed records rather than crashing the application.
        }
    }

    std::sort(
        records.begin(),
        records.end(),
        [](const MaintenanceRecord& a, const MaintenanceRecord& b)
        {
            return a.getId() < b.getId();
        }
    );

    return true;
}

bool MaintenanceTracker::saveToFile() const
{
    std::ofstream output(dataFile);
    if (!output)
    {
        return false;
    }

    for (const MaintenanceRecord& record : records)
    {
        output << record.getId() << '|'
               << record.getVehicle() << '|'
               << record.getService() << '|'
               << record.getServiceMileage() << '|'
               << record.getCurrentMileage() << '|'
               << record.getIntervalMiles() << '\n';
    }

    return true;
}

void MaintenanceTracker::seedDefaultData()
{
    records = {
        MaintenanceRecord(1001, "2019 Ford Fusion", "Engine Oil", 59500, 62250, 5000),
        MaintenanceRecord(1002, "2017 Toyota Camry", "Engine Oil", 157500, 160200, 5000),
        MaintenanceRecord(1003, "2017 Toyota Camry", "Brake Inspection", 154000, 160200, 6000),
        MaintenanceRecord(1004, "2019 Ford Fusion", "Cabin Air Filter", 60000, 62250, 15000)
    };
}

int MaintenanceTracker::binarySearchById(int id) const
{
    int left = 0;
    int right = static_cast<int>(records.size()) - 1;

    while (left <= right)
    {
        const int mid = left + (right - left) / 2;
        const int middleId = records[mid].getId();

        if (middleId == id)
        {
            return mid;
        }

        if (middleId < id)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return -1;
}

bool MaintenanceTracker::addRecord(const MaintenanceRecord& record)
{
    if (binarySearchById(record.getId()) != -1)
    {
        return false;
    }

    const auto position = std::lower_bound(
        records.begin(),
        records.end(),
        record.getId(),
        [](const MaintenanceRecord& item, int id)
        {
            return item.getId() < id;
        }
    );

    records.insert(position, record);
    return true;
}

bool MaintenanceTracker::updateCurrentMileage(int id, int mileage)
{
    const int index = binarySearchById(id);
    if (index == -1)
    {
        return false;
    }

    records[index].setCurrentMileage(mileage);
    return true;
}

void MaintenanceTracker::displayHeader() const
{
    std::cout << "\n===========================================================================================\n";
    std::cout << "                           VEHICLE MAINTENANCE RECORDS\n";
    std::cout << "===========================================================================================\n";
    std::cout << std::left
              << std::setw(7)  << "ID"
              << std::setw(22) << "Vehicle"
              << std::setw(22) << "Service"
              << std::setw(10) << "Current"
              << std::setw(10) << "Next Due"
              << std::setw(11) << "Remaining"
              << "Status\n";
    std::cout << "-------------------------------------------------------------------------------------------\n";
}

void MaintenanceTracker::displayRecord(const MaintenanceRecord& record) const
{
    std::cout << std::left
              << std::setw(7)  << record.getId()
              << std::setw(22) << record.getVehicle()
              << std::setw(22) << record.getService()
              << std::setw(10) << record.getCurrentMileage()
              << std::setw(10) << record.getNextDueMileage()
              << std::setw(11) << record.getMilesRemaining()
              << record.getStatus() << '\n';
}

void MaintenanceTracker::displayAll() const
{
    displayHeader();

    if (records.empty())
    {
        std::cout << "No maintenance records are stored.\n";
        return;
    }

    for (const MaintenanceRecord& record : records)
    {
        displayRecord(record);
    }
}

void MaintenanceTracker::searchAndDisplayById(int id) const
{
    const int index = binarySearchById(id);

    if (index == -1)
    {
        std::cout << "\nNo maintenance record found with ID " << id << ".\n";
        return;
    }

    displayHeader();
    displayRecord(records[index]);
}

std::string MaintenanceTracker::toLower(std::string value)
{
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),
        [](unsigned char ch)
        {
            return static_cast<char>(std::tolower(ch));
        }
    );

    return value;
}

void MaintenanceTracker::searchByKeyword(const std::string& keyword) const
{
    const std::string target = toLower(keyword);
    bool found = false;

    for (const MaintenanceRecord& record : records)
    {
        const std::string vehicle = toLower(record.getVehicle());
        const std::string service = toLower(record.getService());

        if (vehicle.find(target) != std::string::npos ||
            service.find(target) != std::string::npos)
        {
            if (!found)
            {
                displayHeader();
            }

            displayRecord(record);
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "\nNo records matched \"" << keyword << "\".\n";
    }
}

int MaintenanceTracker::getRecordCount() const
{
    return static_cast<int>(records.size());
}
