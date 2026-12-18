#include "Permit.h"

Permit::Permit(const std::string& id, const std::string& plate, std::time_t expiry)
    : permitId(id), plateNumber(plate), semester(""),
      status(PermitStatus::Pending), issueDate(0), expiryDate(expiry) {}

bool Permit::approve(std::time_t now) {
    if (status != PermitStatus::Pending) return false;
    status = PermitStatus::Approved;
    issueDate = now;
    return true;
}

bool Permit::reject() {
    if (status != PermitStatus::Pending) return false;
    status = PermitStatus::Rejected;
    return true;
}

bool Permit::expire() {
    if (status != PermitStatus::Approved) return false;
    status = PermitStatus::Expired;
    return true;
}

bool Permit::renew(std::time_t newExpiry) {
    if (status != PermitStatus::Approved && status != PermitStatus::Expired) return false;
    status = PermitStatus::Pending;
    expiryDate = newExpiry;
    issueDate = 0;
    return true;
}

bool Permit::isValid(std::time_t now) const {
    return status == PermitStatus::Approved && now <= expiryDate;
}

bool Permit::refreshStatus(std::time_t now) {
    if (status == PermitStatus::Approved && now > expiryDate) return expire();
    return false;
}

void Permit::restore(PermitStatus s, std::time_t issue, std::time_t expiry) {
    status = s;
    issueDate = issue;
    expiryDate = expiry;
}
