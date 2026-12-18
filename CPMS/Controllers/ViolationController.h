#pragma once
#include <vector>
#include "../Models/Violation.h"
class ViolationController {
private:
    std::vector<Violation> violations;
    int approvedCountForPlate(const std::string& plate) const;
public:
    ViolationController();
    bool recordViolation(const Violation& violation);
    bool approveViolation(const std::string& id);
    bool rejectViolation(const std::string& id);
    bool confirmPayment(const std::string& id, bool externalPaymentConfirmed);
    const std::vector<Violation>& getViolations() const;
    double outstandingFines(const std::string& plate) const;
};