#pragma once

#include "Asset.hpp"

#include <memory>
#include <string>
#include <vector>

class ReportGenerator {
public:
    static void generate(const std::vector<std::unique_ptr<Asset>>& assets,
                         const std::vector<std::string>& clients,
                         const std::string& outputFile);
};
