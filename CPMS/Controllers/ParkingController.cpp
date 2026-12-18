#include "ParkingController.h"
ParkingController::ParkingController(const ParkingZone& z) : zone(z) {}
bool ParkingController::addSpace(const std::string& id) {
    return zone.addParkingSpace(ParkingSpace(id));
}
bool ParkingController::parkInSpace(const std::string& id, bool permit) {
    return permit && zone.allocateSpace(id);
}
bool ParkingController::vehicleExit(const std::string& id) { return zone.releaseSpace(id); }
const ParkingZone& ParkingController::getZone() const { return zone; }