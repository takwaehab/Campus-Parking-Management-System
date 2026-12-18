#include "Vehicle.h"

Vehicle::Vehicle(const std::string& plate, const std::string& vehicleModel,
                 const std::string& vehicleColor, bool active)
    : plateNumber(plate), model(vehicleModel), color(vehicleColor),
      isActive(active), permit(nullptr), violationCount(0) {}

std::string Vehicle::getPlateNumber() const { return plateNumber; }
std::string Vehicle::getModel() const { return model; }
std::string Vehicle::getColor() const { return color; }
bool Vehicle::getIsActive() const { return isActive; }
Permit* Vehicle::getPermit() const { return permit; }
int Vehicle::getViolationCount() const { return violationCount; }

void Vehicle::setPlateNumber(const std::string& value) { plateNumber = value; }
void Vehicle::setModel(const std::string& value) { model = value; }
void Vehicle::setColor(const std::string& value) { color = value; }
void Vehicle::setActive(bool active) { isActive = active; }
void Vehicle::setPermit(Permit* value) { permit = value; }
void Vehicle::incrementViolationCount() { ++violationCount; }
