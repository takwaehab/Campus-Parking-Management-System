#include "ViolationController.h"
ViolationController::ViolationController() = default;
int ViolationController::approvedCountForPlate(const std::string& plate) const {
    int n = 0;
    for (const auto& v : violations)
        if (v.getPlateNumber() == plate && v.getReviewStatus() == "Approved") ++n;
    return n;
}
bool ViolationController::recordViolation(const Violation& v) {
    for (const auto& x : violations) if (x.getViolationId() == v.getViolationId()) return false;
    violations.push_back(v); return true;
}
bool ViolationController::approveViolation(const std::string& id) {
    for (auto& v : violations) if (v.getViolationId() == id && v.getReviewStatus() == "Pending")
        return v.approve(approvedCountForPlate(v.getPlateNumber()) + 1);
    return false;
}
bool ViolationController::rejectViolation(const std::string& id) {
    for (auto& v : violations) if (v.getViolationId() == id) return v.reject();
    return false;
}
bool ViolationController::confirmPayment(const std::string& id, bool confirmed) {
    for (auto& v : violations) if (v.getViolationId() == id) return v.confirmFinePayment(confirmed);
    return false;
}
const std::vector<Violation>& ViolationController::getViolations() const { return violations; }
double ViolationController::outstandingFines(const std::string& plate) const {
    double total = 0;
    for (const auto& v : violations)
        if (v.getPlateNumber() == plate && v.getReviewStatus() == "Approved" &&
            v.getFine().getPaymentStatus() == "Unpaid") total += v.getFine().getAmountDue();
    return total;
}