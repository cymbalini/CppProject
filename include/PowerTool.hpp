#pragma once

#include "Asset.hpp"

// Dziedziczenie: narzedzie korzysta ze wspolnych pol Asset i dodaje dane techniczne.
class PowerTool : public Asset {
private:
    std::string powerSource;
    double weight;
    bool requiresInspection;

public:
    PowerTool();
    PowerTool(const std::string& id, const std::string& name, double dailyRate,
              const std::string& powerSource, double weight, bool requiresInspection,
              bool isAvailable = true);

    std::string getPowerSource() const;
    double getWeight() const;
    bool getRequiresInspection() const;
    void setPowerSource(const std::string& source);
    void setWeight(double newWeight);
    void setRequiresInspection(bool required);

    double calculateRentalCost(int days) const override;
    std::string getDescription() const override;
    std::string serialize() const override;
    void deserialize(const std::string& line) override;
};
