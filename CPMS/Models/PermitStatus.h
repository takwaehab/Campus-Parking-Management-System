#pragma once
#include <string>

enum class PermitStatus { Pending, Approved, Rejected, Expired };

inline std::string toString(PermitStatus s) {
    switch (s) {
        case PermitStatus::Pending:  return "Pending";
        case PermitStatus::Approved: return "Approved";
        case PermitStatus::Rejected: return "Rejected";
        case PermitStatus::Expired:  return "Expired";
    }
    return "Unknown";
}

inline PermitStatus statusFromString(const std::string& s) {
    if (s == "Approved") return PermitStatus::Approved;
    if (s == "Rejected") return PermitStatus::Rejected;
    if (s == "Expired")  return PermitStatus::Expired;
    return PermitStatus::Pending;
}
