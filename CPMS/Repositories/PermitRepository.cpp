
#include "PermitRepository.h"
#include "../Models/VisitorPermit.h"
#include <fstream>
#include <algorithm>

namespace {
    // Commas would break the CSV format, so replace them.
    std::string clean(std::string s) {
        std::replace(s.begin(), s.end(), ',', ' ');
        return s;
    }

    std::vector<std::string> splitCsv(const std::string& line) {
        std::vector<std::string> fields;
        std::string current;
        for (char c : line) {
            if (c == ',') { fields.push_back(current); current.clear(); }
            else if (c != '\r') current += c;
        }
        fields.push_back(current);
        return fields;
    }
}

CsvPermitRepository::CsvPermitRepository(const std::string& filePath) : path(filePath) {}

bool CsvPermitRepository::save(const std::vector<std::unique_ptr<Permit>>& permits) {
    std::ofstream out(path);
    if (!out) return false;   // e.g. the data folder does not exist

    out << "type,id,plate,status,issue,expiry,semester,visitorName,visitorId\n";
    for (const auto& p : permits) {
        std::string vName, vId;
        const VisitorPermit* v = dynamic_cast<const VisitorPermit*>(p.get());
        if (v) {
            vName = clean(v->getVisitorName());
            vId = clean(v->getVisitorId());
        }
        out << p->getType() << ',' << p->getId() << ',' << p->getPlate() << ','
            << toString(p->getStatus()) << ',' << p->getIssueDate() << ','
            << p->getExpiryDate() << ',' << clean(p->getSemester()) << ','
            << vName << ',' << vId << '\n';
    }
    return true;
}

std::vector<std::unique_ptr<Permit>> CsvPermitRepository::load() {
    std::vector<std::unique_ptr<Permit>> result;
    std::ifstream in(path);
    if (!in) return result;   // no file yet: start empty

    std::string line;
    std::getline(in, line);   // skip header
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::vector<std::string> f = splitCsv(line);
        if (f.size() < 9) continue;   // skip damaged rows
        try {
            PermitStatus st = statusFromString(f[3]);
            std::time_t issue = static_cast<std::time_t>(std::stoll(f[4]));
            std::time_t expiry = static_cast<std::time_t>(std::stoll(f[5]));

            std::unique_ptr<Permit> p;
            if (f[0] == "VISITOR")
                p = std::make_unique<VisitorPermit>(f[1], f[2], f[7], f[8]);
            else
                p = std::make_unique<Permit>(f[1], f[2], expiry);

            p->setSemester(f[6]);
            p->restore(st, issue, expiry);
            result.push_back(std::move(p));
        } catch (...) {
            continue;
        }
    }
    return result;
}
