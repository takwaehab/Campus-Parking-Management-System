#pragma once
#include <string>
#include <vector>
#include "ParkingSpace.h"

class ParkingZone {
private:
    std::string zoneId, name;
    int capacity;
    std::vector<ParkingSpace> parkingSpaces; // composition: zone contains its spaces
public:
    ParkingZone(const std::string& id = "", const std::string& zoneName = "");
    std::string getZoneId() const;
    std::string getName() const;
    int getCapacity() const;
    int getAvailableCount() const;
    bool addParkingSpace(const ParkingSpace& space);
    bool allocateSpace(const std::string& spaceId);
    bool releaseSpace(const std::string& spaceId);
    const std::vector<ParkingSpace>& getParkingSpaces() const;
};