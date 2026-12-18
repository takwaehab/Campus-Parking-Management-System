
#pragma once
#include <memory>
#include <vector>
#include "../Models/Permit.h"

class IPermitRepository {
public:
    virtual ~IPermitRepository() = default;
    virtual bool save(const std::vector<std::unique_ptr<Permit>>& permits) = 0;
    virtual std::vector<std::unique_ptr<Permit>> load() = 0;
};
