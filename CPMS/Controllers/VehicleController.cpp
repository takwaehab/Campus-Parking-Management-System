#include "VehicleController.h"
#include "../Models/UniversityMember.h"

VehicleController::RegisteredVehicle::RegisteredVehicle(
    const Vehicle& vehicleValue, const std::string& ownerId)
    : vehicle(vehicleValue), ownerUserId(ownerId) {}

bool VehicleController::registerVehicle(const UniversityMember& owner, const Vehicle& vehicle)
{
    if (!owner.getIsActive() || vehicle.getPlateNumber().empty() || !vehicle.getIsActive())
        return false;
    if (findVehicleByPlate(vehicle.getPlateNumber()) != nullptr)
        return false;

    std::size_t ownedCount = 0;
    for (const auto& record : vehicles)
        if (record.ownerUserId == owner.getUserId()) ++ownedCount;
    if (ownedCount >= MAX_VEHICLES_PER_MEMBER) return false;

    vehicles.emplace_back(vehicle, owner.getUserId());
    return true;
}

Vehicle* VehicleController::findVehicleByPlate(const std::string& plate)
{
    for (auto& record : vehicles)
        if (record.vehicle.getPlateNumber() == plate) return &record.vehicle;
    return nullptr;
}

const Vehicle* VehicleController::findVehicleByPlate(const std::string& plate) const
{
    for (const auto& record : vehicles)
        if (record.vehicle.getPlateNumber() == plate) return &record.vehicle;
    return nullptr;
}

std::vector<const Vehicle*> VehicleController::getVehiclesForMember(const std::string& ownerId) const
{
    std::vector<const Vehicle*> result;
    for (const auto& record : vehicles)
        if (record.ownerUserId == ownerId) result.push_back(&record.vehicle);
    return result;
}

bool VehicleController::deactivateVehicle(const std::string& plate)
{
    Vehicle* vehicle = findVehicleByPlate(plate);
    if (!vehicle) return false;
    vehicle->setActive(false);
    return true;
}

std::size_t VehicleController::getVehicleCount() const { return vehicles.size(); }
