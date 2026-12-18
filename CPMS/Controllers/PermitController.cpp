#include "PermitController.h"
#include "../Models/VisitorPermit.h"
#include <iomanip>
#include <sstream>

PermitController::PermitController(IPermitRepository& repository)
    : repo(repository), permits(repository.load()) {}

std::string PermitController::generateId(const std::string& prefix) const {
    std::ostringstream os;
    os << prefix << std::setw(3) << std::setfill('0') << (permits.size() + 1);
    return os.str();
}

Permit* PermitController::findById(const std::string& id) {
    for (auto& p : permits)
        if (p->getId() == id) return p.get();
    return nullptr;
}

bool PermitController::persist() {
    return repo.save(permits);
}

Result PermitController::applyForPermit(const std::string& plate, const std::string& semester,
                                        std::time_t semesterEnd) {
    if (plate.empty() || semester.empty())
        return {false, "Plate number and semester are required.", ""};

    // BR-01: one application per vehicle per semester.
    // (A Rejected application may be resubmitted.)
    for (const auto& p : permits) {
        if (p->getType() == "MEMBER" && p->getPlate() == plate && p->getSemester() == semester &&
            (p->getStatus() == PermitStatus::Pending || p->getStatus() == PermitStatus::Approved))
            return {false, "A permit application already exists for this vehicle this semester.", ""};
    }

    std::string id = generateId("P-");
    auto permit = std::make_unique<Permit>(id, plate, semesterEnd);
    permit->setSemester(semester);
    permits.push_back(std::move(permit));

    if (!persist()) return {true, "Application submitted (Pending), but saving to file failed.", id};
    return {true, "Application submitted. Status: Pending.", id};
}

Result PermitController::reviewApplication(const std::string& permitId, bool approve,
                                           std::time_t now) {
    Permit* p = findById(permitId);
    if (!p) return {false, "Permit not found.", ""};

    bool changed = approve ? p->approve(now) : p->reject();
    if (!changed) return {false, "Only Pending applications can be reviewed.", permitId};

    persist();
    return {true, approve ? "Permit approved." : "Permit rejected.", permitId};
}

Result PermitController::renewPermit(const std::string& permitId, const std::string& newSemester,
                                     std::time_t newSemesterEnd) {
    Permit* p = findById(permitId);
    if (!p) return {false, "No existing permit found.", ""};
    if (p->getType() != "MEMBER") return {false, "Visitor permits cannot be renewed.", permitId};
    if (p->getSemester() == newSemester) return {false, "Renewal must be for the next semester.", permitId};

    if (!p->renew(newSemesterEnd))
        return {false, "Only Approved or Expired permits can be renewed.", permitId};

    p->setSemester(newSemester);
    persist();
    return {true, "Renewal submitted. Status: Pending.", permitId};
}

Result PermitController::requestVisitorPermit(const std::string& plate, const std::string& name,
                                              const std::string& visitorIdNo) {
    // BR-06: all details are required.
    if (plate.empty() || name.empty() || visitorIdNo.empty())
        return {false, "Visitor name, ID and plate number are required.", ""};

    std::string id = generateId("V-");
    permits.push_back(std::make_unique<VisitorPermit>(id, plate, name, visitorIdNo));
    persist();
    return {true, "Visitor request submitted. Waiting for administrator approval.", id};
}

int PermitController::refreshAll(std::time_t now) {
    int count = 0;
    for (auto& p : permits)
        if (p->refreshStatus(now)) ++count;   // polymorphic call
    if (count > 0) persist();
    return count;
}

bool PermitController::hasValidPermit(const std::string& plate, std::time_t now) const {
    for (const auto& p : permits)
        if (p->getPlate() == plate && p->isValid(now)) return true;
    return false;
}

const Permit* PermitController::getPermit(const std::string& permitId) const {
    for (const auto& p : permits)
        if (p->getId() == permitId) return p.get();
    return nullptr;
}
