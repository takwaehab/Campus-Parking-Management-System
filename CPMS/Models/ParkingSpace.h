#pragma once
#include <string>

class ParkingSpace {
private:
    std::string spaceId;
    std::string status; // Free, Occupied, Restricted, Closed
public:
    ParkingSpace(const std::string& id = "", const std::string& initialStatus = "Free");
    std::string getSpaceId() const;
    std::string getStatus() const;
    bool setStatus(const std::string& newStatus);
};