#include "Violation.h"
Violation::Violation(const std::string& id, const Vehicle& v, const std::string& t,
                     const std::string& place, const std::string& time)
    : violationId(id), type(t), location(place), dateTime(time),
      reviewStatus("Pending"), vehicle(v), fine("F-" + id) {}
std::string Violation::getViolationId() const { return violationId; }
std::string Violation::getType() const { return type; }
std::string Violation::getLocation() const { return location; }
std::string Violation::getDateTime() const { return dateTime; }
std::string Violation::getReviewStatus() const { return reviewStatus; }
std::string Violation::getPlateNumber() const { return vehicle.getPlateNumber(); }
Fine Violation::getFine() const { return fine; }
bool Violation::approve(int n) {
    if (reviewStatus != "Pending") return false;
    fine.setAmountDue(Fine::calculateAmount(n)); reviewStatus = "Approved"; return true;
}
bool Violation::reject() {
    if (reviewStatus != "Pending") return false;
    reviewStatus = "Rejected"; return true;
}
bool Violation::confirmFinePayment(bool confirmed) {
    if (reviewStatus != "Approved") return false;
    fine.markPaid(confirmed);
    return fine.getPaymentStatus() == "Paid";
}