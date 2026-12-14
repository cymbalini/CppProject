#pragma once

#include "Asset.hpp"

// Druga klasa pochodna; nadpisuje te same metody polimorficzne co PowerTool.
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
    void setProcessor(const std::string& newProcessor);
    void setRamGB(int newRamGB);
    void setStorageGB(int newStorageGB);
    void setOs(const std::string& newOs);

    double calculateRentalCost(int days) const override;
    std::string getDescription() const override;
    std::string serialize() const override;
    void deserialize(const std::string& line) override;
};
