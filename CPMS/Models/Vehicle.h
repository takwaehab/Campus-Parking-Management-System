#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>

class Permit; // Defined by Member 2. Vehicle keeps a non-owning association.

class Vehicle
{
private:
    std::string plateNumber;
    std::string model;
    std::string color;
    bool isActive;
    Permit* permit;       // Non-owning pointer; PermitController/repository owns permits.
    int violationCount;

public:
    // The first three parameters preserve compatibility with Member 3's Vehicle constructor.
    Vehicle(const std::string& plate = "", const std::string& vehicleModel = "",
            const std::string& vehicleColor = "", bool active = true);

    std::string getPlateNumber() const;
    std::string getModel() const;
    std::string getColor() const;
    bool getIsActive() const;
    Permit* getPermit() const;
    int getViolationCount() const;

    void setPlateNumber(const std::string& plate);
    void setModel(const std::string& vehicleModel);
    void setColor(const std::string& vehicleColor);
    void setActive(bool active);
    void setPermit(Permit* vehiclePermit);
    void incrementViolationCount();
};

#endif
