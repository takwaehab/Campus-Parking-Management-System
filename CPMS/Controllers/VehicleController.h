#ifndef VEHICLE_CONTROLLER_H
#define VEHICLE_CONTROLLER_H

#include "../Models/Vehicle.h"
#include <string>
#include <vector>

class UniversityMember;

class VehicleController
{
private:
    struct RegisteredVehicle
    {
        Vehicle vehicle;
        std::string ownerUserId;
        RegisteredVehicle(const Vehicle& vehicle, const std::string& ownerUserId);
    };
    std::vector<RegisteredVehicle> vehicles;
    static constexpr std::size_t MAX_VEHICLES_PER_MEMBER = 3;

public:
    // BR-02: no more than three registered vehicles per student/staff account.
    bool registerVehicle(const UniversityMember& owner, const Vehicle& vehicle);
    Vehicle* findVehicleByPlate(const std::string& plateNumber);
    const Vehicle* findVehicleByPlate(const std::string& plateNumber) const;
    std::vector<const Vehicle*> getVehiclesForMember(const std::string& ownerUserId) const;
    bool deactivateVehicle(const std::string& plateNumber);
    std::size_t getVehicleCount() const;
};

#endif
