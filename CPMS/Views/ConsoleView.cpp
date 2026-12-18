
#include "ConsoleView.h"
#include <iostream>

void ConsoleView::showMenu() const {
    std::cout << "\n========== CPMS MAIN MENU ==========\n";
    std::cout << "1. User Management\n";
    std::cout << "2. Vehicle Management\n";
    std::cout << "3. Permit Management\n";
    std::cout << "4. Parking Management\n";
    std::cout << "5. Violation Management\n";
    std::cout << "6. Exit\n";
    std::cout << "Choose an option: ";
}

void ConsoleView::showParking(const ParkingController& c) const {
    const auto& z = c.getZone();

    std::cout << "\nZone: " << z.getName()
              << " | Capacity: " << z.getCapacity()
              << " | Available: " << z.getAvailableCount() << '\n';

    for (const auto& s : z.getParkingSpaces()) {
        std::cout << s.getSpaceId() << " : "
                  << s.getStatus() << '\n';
    }
}

void ConsoleView::showViolations(const ViolationController& c) const {
    for (const auto& v : c.getViolations()) {
        Fine f = v.getFine();

        std::cout << "Violation " << v.getViolationId()
                  << " | Plate: " << v.getPlateNumber()
                  << " | " << v.getType()
                  << " | " << v.getReviewStatus()
                  << " | Fine: " << f.getAmountDue()
                  << " EGP | " << f.getPaymentStatus() << '\n';
    }
}
