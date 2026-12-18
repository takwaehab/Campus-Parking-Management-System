#pragma once
#include "Permit.h"

class VisitorPermit : public Permit {
private:
    std::string visitorName;
    std::string visitorId;
    static const int VALID_HOURS = 24;   // BR-07

public:
    VisitorPermit(const std::string& id, const std::string& plate,
                  const std::string& name, const std::string& visitorIdNo);

    bool isValid(std::time_t now) const override;
    bool refreshStatus(std::time_t now) override;
    std::string getType() const override { return "VISITOR"; }

    void updateExpiry(std::time_t now);

    const std::string& getVisitorName() const { return visitorName; }
    const std::string& getVisitorId() const { return visitorId; }
};
