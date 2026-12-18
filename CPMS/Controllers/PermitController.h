
#pragma once
#include <memory>
#include <string>
#include <vector>
#include "../Repositories/IPermitRepository.h"

struct Result {
    bool ok;
    std::string message;
    std::string id;   // permit ID when one is created
};

class PermitController {
private:
    IPermitRepository& repo;
    std::vector<std::unique_ptr<Permit>> permits;

    std::string generateId(const std::string& prefix) const;
    Permit* findById(const std::string& id);
    bool persist();

public:
    explicit PermitController(IPermitRepository& repository);

    // UC-02 / FR2 / BR-01 / BR-03
    Result applyForPermit(const std::string& plate, const std::string& semester,
                          std::time_t semesterEnd);

    // FR3 / BR-08
    Result reviewApplication(const std::string& permitId, bool approve, std::time_t now);

    // UC-05 / FR5
    Result renewPermit(const std::string& permitId, const std::string& newSemester,
                       std::time_t newSemesterEnd);

    // UC-08 / FR8 / BR-06
    Result requestVisitorPermit(const std::string& plate, const std::string& name,
                                const std::string& visitorIdNo);

    // Moves overdue permits to Expired (semester end or 24 hours).
    int refreshAll(std::time_t now);

    // For the gate / security (FR6): true only for an Approved, unexpired permit.
    bool hasValidPermit(const std::string& plate, std::time_t now) const;

    const Permit* getPermit(const std::string& permitId) const;
    const std::vector<std::unique_ptr<Permit>>& getAll() const { return permits; }
};
