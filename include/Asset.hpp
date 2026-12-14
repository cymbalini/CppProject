#pragma once

#include <string>

// Klasa abstrakcyjna: wspolne dane sprzetu i polimorficzny kontrakt dla klas pochodnych.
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
    void setName(const std::string& newName);
    void setDailyRate(double newDailyRate);
    void setIsAvailable(bool available);

    // Metody czysto wirtualne wymuszaja implementacje w PowerTool i ITEquipment.
    virtual double calculateRentalCost(int days) const = 0;
    virtual std::string getDescription() const = 0;
    virtual std::string serialize() const = 0;
    virtual void deserialize(const std::string& line) = 0;

protected:
    static void validateCommonData(const std::string& id, const std::string& name,
                                   double dailyRate);
};
