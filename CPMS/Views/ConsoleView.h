
#pragma once
#include "../Controllers/ParkingController.h"
#include "../Controllers/ViolationController.h"

class ConsoleView {
public:
    void showMenu() const;
    void showParking(const ParkingController& controller) const;
    void showViolations(const ViolationController& controller) const;
};
