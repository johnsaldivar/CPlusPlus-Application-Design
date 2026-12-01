#ifndef MAINTENANCE_RECORD_H
#define MAINTENANCE_RECORD_H

#include <string>

class MaintenanceRecord
{
private:
    int id;
    std::string vehicle;
    std::string service;
    int serviceMileage;
    int currentMileage;
    int intervalMiles;

public:
    MaintenanceRecord();
    MaintenanceRecord(
        int id,
        const std::string& vehicle,
        const std::string& service,
        int serviceMileage,
        int currentMileage,
        int intervalMiles
    );

    int getId() const;
    const std::string& getVehicle() const;
    const std::string& getService() const;
    int getServiceMileage() const;
    int getCurrentMileage() const;
    int getIntervalMiles() const;

    void setCurrentMileage(int mileage);

    int getNextDueMileage() const;
    int getMilesRemaining() const;
    std::string getStatus() const;
};

#endif
