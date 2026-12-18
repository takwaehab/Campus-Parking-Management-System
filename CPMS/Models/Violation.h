#pragma once
#include <string>
#include "Fine.h"
#include "Vehicle.h"

class Violation {
private:
    std::string violationId, type, location, dateTime, reviewStatus;
    Vehicle vehicle;
    Fine fine;
public:
    Violation(const std::string& id, const Vehicle& v, const std::string& violationType,
              const std::string& place, const std::string& time);
    std::string getViolationId() const;
    std::string getType() const;
    std::string getLocation() const;
    std::string getDateTime() const;
    std::string getReviewStatus() const;
    std::string getPlateNumber() const;
    Fine getFine() const;
    bool approve(int approvedViolationNumber);
    bool reject();
    bool confirmFinePayment(bool externalPaymentConfirmed);
};