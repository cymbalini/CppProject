#pragma once

#include "Asset.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

struct ReportData {
    const std::vector<std::unique_ptr<Asset>>& assets;
    const std::vector<std::string>& clients;
    const std::vector<std::string>& rentals;
    std::optional<double> totalRevenue;
};

class ReportGenerator {
public:
    static void generate(const ReportData& data, const std::string& outputFile);
};
