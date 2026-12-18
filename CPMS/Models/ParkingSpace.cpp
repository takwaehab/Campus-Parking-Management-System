#include "ParkingSpace.h"
ParkingSpace::ParkingSpace(const std::string& id, const std::string& initialStatus)
    : spaceId(id), status(initialStatus) {}
std::string ParkingSpace::getSpaceId() const { return spaceId; }
std::string ParkingSpace::getStatus() const { return status; }
bool ParkingSpace::setStatus(const std::string& s) {
    if (s != "Free" && s != "Occupied" && s != "Restricted" && s != "Closed") return false;
    status = s; return true;
}