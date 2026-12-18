#include "ParkingZone.h"
ParkingZone::ParkingZone(const std::string& id, const std::string& n)
    : zoneId(id), name(n), capacity(0) {}
std::string ParkingZone::getZoneId() const { return zoneId; }
std::string ParkingZone::getName() const { return name; }
int ParkingZone::getCapacity() const { return capacity; }
int ParkingZone::getAvailableCount() const {
    int n = 0; for (const auto& s : parkingSpaces) if (s.getStatus() == "Free") ++n;
    return n;
}
bool ParkingZone::addParkingSpace(const ParkingSpace& s) {
    for (const auto& x : parkingSpaces) if (x.getSpaceId() == s.getSpaceId()) return false;
    parkingSpaces.push_back(s); capacity = static_cast<int>(parkingSpaces.size()); return true;
}
bool ParkingZone::allocateSpace(const std::string& id) {
    for (auto& s : parkingSpaces) if (s.getSpaceId() == id && s.getStatus() == "Free")
        return s.setStatus("Occupied");
    return false;
}
bool ParkingZone::releaseSpace(const std::string& id) {
    for (auto& s : parkingSpaces) if (s.getSpaceId() == id && s.getStatus() == "Occupied")
        return s.setStatus("Free");
    return false;
}
const std::vector<ParkingSpace>& ParkingZone::getParkingSpaces() const { return parkingSpaces; }