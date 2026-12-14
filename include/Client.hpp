#pragma once

#include <string>
#include <vector>

class Client {
public:
    class HistoryRecord {
    public:
        HistoryRecord() = default;
        HistoryRecord(std::string rentalId, std::string assetId,
                      std::string date, double cost, std::string status);

        const std::string& getRentalId() const noexcept;
        const std::string& getAssetId() const noexcept;
        const std::string& getDate() const noexcept;
        double getCost() const noexcept;
        const std::string& getStatus() const noexcept;
        void setDate(std::string date);
        void setCost(double cost) noexcept;
        void setStatus(std::string status);

    private:
        std::string rentalId_;
        std::string assetId_;
        std::string date_;
        double cost_ = 0.0;
        std::string status_;
    };

    Client() = default;
    Client(std::string id, std::string name, std::string contact = {});

    const std::string& getId() const noexcept;
    const std::string& getName() const noexcept;
    const std::string& getContact() const noexcept;
    const std::vector<HistoryRecord>& getHistory() const noexcept;
    void updateDetails(std::string name, std::string contact);
    void addHistoryRecord(HistoryRecord record);
    HistoryRecord* findHistoryRecord(const std::string& rentalId) noexcept;
    const HistoryRecord* findHistoryRecord(const std::string& rentalId) const noexcept;
    bool removeHistoryRecord(const std::string& rentalId);

    std::string serialize() const;
    void deserialize(const std::string& line);

private:
    std::string id_;
    std::string name_;
    std::string contact_;
    std::vector<HistoryRecord> history_;
};
