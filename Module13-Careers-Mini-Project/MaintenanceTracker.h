#ifndef MAINTENANCE_TRACKER_H
#define MAINTENANCE_TRACKER_H

#include <string>
#include <vector>

#include "MaintenanceRecord.h"

class MaintenanceTracker
{
private:
    std::vector<MaintenanceRecord> records;
    std::string dataFile;

    static std::string toLower(std::string value);
    void displayHeader() const;
    void displayRecord(const MaintenanceRecord& record) const;

public:
    explicit MaintenanceTracker(const std::string& dataFile);

    bool loadFromFile();
    bool saveToFile() const;
    void seedDefaultData();

    int binarySearchById(int id) const;
    bool addRecord(const MaintenanceRecord& record);
    bool updateCurrentMileage(int id, int mileage);

    void displayAll() const;
    void searchAndDisplayById(int id) const;
    void searchByKeyword(const std::string& keyword) const;

    int getRecordCount() const;
};

#endif
