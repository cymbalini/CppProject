#pragma once

#include "Asset.hpp"

class ITEquipment : public Asset {
private:
    std::string processor;
    int ramGB;
    int storageGB;
    std::string os;

public:
    ITEquipment();
    ITEquipment(const std::string& id, const std::string& name, double dailyRate,
                const std::string& processor, int ramGB, int storageGB,
                const std::string& os, bool isAvailable = true);

    std::string getProcessor() const;
    int getRamGB() const;
    int getStorageGB() const;
    std::string getOs() const;

    double calculateRentalCost(int days) const override;
    std::string serialize() const override;
    void deserialize(const std::string& line) override;
};
