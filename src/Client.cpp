#include "Client.hpp"

#include <utility>

Client::HistoryRecord::HistoryRecord(std::string rentalId, std::string assetId,
                                     std::string date, double cost, std::string status)
    : rentalId_(std::move(rentalId)), assetId_(std::move(assetId)),
      date_(std::move(date)), cost_(cost), status_(std::move(status)) {}

const std::string& Client::HistoryRecord::getRentalId() const noexcept { return rentalId_; }
const std::string& Client::HistoryRecord::getAssetId() const noexcept { return assetId_; }
const std::string& Client::HistoryRecord::getDate() const noexcept { return date_; }
double Client::HistoryRecord::getCost() const noexcept { return cost_; }
const std::string& Client::HistoryRecord::getStatus() const noexcept { return status_; }
void Client::HistoryRecord::setDate(std::string date) { date_ = std::move(date); }
void Client::HistoryRecord::setCost(double cost) noexcept { cost_ = cost; }
void Client::HistoryRecord::setStatus(std::string status) { status_ = std::move(status); }

Client::Client(std::string id, std::string name, std::string contact)
    : id_(std::move(id)), name_(std::move(name)), contact_(std::move(contact)) {}

const std::string& Client::getId() const noexcept { return id_; }
const std::string& Client::getName() const noexcept { return name_; }
const std::string& Client::getContact() const noexcept { return contact_; }
const std::vector<Client::HistoryRecord>& Client::getHistory() const noexcept { return history_; }

void Client::addHistoryRecord(HistoryRecord record) {
    history_.push_back(std::move(record));
}

Client::HistoryRecord* Client::findHistoryRecord(const std::string& rentalId) noexcept {
    for (auto& record : history_) {
        if (record.getRentalId() == rentalId) return &record;
    }
    return nullptr;
}
