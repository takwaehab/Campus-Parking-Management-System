#pragma once
#include "../Models/ParkingZone.h"
class ParkingController {
private:
    ParkingZone zone;
public:
    explicit ParkingController(const ParkingZone& initialZone);
    bool addSpace(const std::string& id);
    bool parkInSpace(const std::string& id, bool approvedValidPermit);
    bool vehicleExit(const std::string& id);
    const ParkingZone& getZone() const;
};