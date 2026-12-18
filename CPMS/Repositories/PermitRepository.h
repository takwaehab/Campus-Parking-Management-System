
#pragma once
#include <string>
#include "IPermitRepository.h"

class CsvPermitRepository : public IPermitRepository {
private:
    std::string path;
public:
    explicit CsvPermitRepository(const std::string& filePath);
    bool save(const std::vector<std::unique_ptr<Permit>>& permits) override;
    std::vector<std::unique_ptr<Permit>> load() override;
};
