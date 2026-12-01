#include "MaintenanceRecord.h"

MaintenanceRecord::MaintenanceRecord()
    : id(0),
      vehicle(""),
      service(""),
      serviceMileage(0),
      currentMileage(0),
      intervalMiles(0)
{
}

MaintenanceRecord::MaintenanceRecord(
    int id,
    const std::string& vehicle,
    const std::string& service,
    int serviceMileage,
    int currentMileage,
    int intervalMiles
)
    : id(id),
      vehicle(vehicle),
      service(service),
      serviceMileage(serviceMileage),
      currentMileage(currentMileage),
      intervalMiles(intervalMiles)
{
}

int MaintenanceRecord::getId() const
{
    return id;
}

const std::string& MaintenanceRecord::getVehicle() const
{
    return vehicle;
}

const std::string& MaintenanceRecord::getService() const
{
    return service;
}

int MaintenanceRecord::getServiceMileage() const
{
    return serviceMileage;
}

int MaintenanceRecord::getCurrentMileage() const
{
    return currentMileage;
}

int MaintenanceRecord::getIntervalMiles() const
{
    return intervalMiles;
}

void MaintenanceRecord::setCurrentMileage(int mileage)
{
    if (mileage >= 0)
    {
        currentMileage = mileage;
    }
}

int MaintenanceRecord::getNextDueMileage() const
{
    return serviceMileage + intervalMiles;
}

int MaintenanceRecord::getMilesRemaining() const
{
    return getNextDueMileage() - currentMileage;
}

std::string MaintenanceRecord::getStatus() const
{
    const int remaining = getMilesRemaining();

    if (remaining <= 0)
    {
        return "OVERDUE";
    }

    if (remaining <= 500)
    {
        return "DUE SOON";
    }

    return "OK";
}
