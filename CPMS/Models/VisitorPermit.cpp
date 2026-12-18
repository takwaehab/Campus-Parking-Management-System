#include "VisitorPermit.h"

VisitorPermit::VisitorPermit(const std::string& id, const std::string& plate,
                             const std::string& name, const std::string& visitorIdNo)
    : Permit(id, plate, 0), visitorName(name), visitorId(visitorIdNo) {}

bool VisitorPermit::isValid(std::time_t now) const {
    if (status != PermitStatus::Approved) return false;
    return (now - issueDate) <= VALID_HOURS * 3600;
}

void VisitorPermit::updateExpiry(std::time_t now) {
    if (status == PermitStatus::Approved && !isValid(now)) expire();
}

bool VisitorPermit::refreshStatus(std::time_t now) {
    PermitStatus before = status;
    updateExpiry(now);
    return before != status;
}
