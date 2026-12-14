#pragma once

#include <string>

class Asset {
protected:
    std::string id;
    std::string name;
    double dailyRate;
    bool isAvailable;

public:
    Asset();
    Asset(const std::string& id, const std::string& name, double dailyRate,
          bool isAvailable = true);
    virtual ~Asset() = default;

    std::string getId() const;
    std::string getName() const;
    double getDailyRate() const;
    bool getIsAvailable() const;
    void setIsAvailable(bool available);

    virtual double calculateRentalCost(int days) const = 0;
    virtual std::string serialize() const = 0;
    virtual void deserialize(const std::string& line) = 0;
};
