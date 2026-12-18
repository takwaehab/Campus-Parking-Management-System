#pragma once
#include <string>
#include <ctime>
#include "PermitStatus.h"

class Permit {
protected:
    std::string permitId;
    std::string plateNumber;
    std::string semester;
    PermitStatus status;
    std::time_t issueDate;
    std::time_t expiryDate;

public:
    Permit(const std::string& id, const std::string& plate, std::time_t expiry);
    virtual ~Permit() = default;

    // Lifecycle (STD-01). Each returns false if the transition is not allowed.
    bool approve(std::time_t now);
    bool reject();
    bool expire();
    bool renew(std::time_t newExpiry);

    // Polymorphic behaviour: VisitorPermit overrides these.
    virtual bool isValid(std::time_t now) const;
    virtual bool refreshStatus(std::time_t now);   // auto-expire if overdue
    virtual std::string getType() const { return "MEMBER"; }

    // Used by the repository when loading from file.
    void restore(PermitStatus s, std::time_t issue, std::time_t expiry);

    PermitStatus getStatus() const { return status; }
    const std::string& getId() const { return permitId; }
    const std::string& getPlate() const { return plateNumber; }
    const std::string& getSemester() const { return semester; }
    void setSemester(const std::string& s) { semester = s; }
    std::time_t getIssueDate() const { return issueDate; }
    std::time_t getExpiryDate() const { return expiryDate; }
};
