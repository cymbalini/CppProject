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
void Client::HistoryRecord::setDate(std::string date) { date_.swap(date); }
void Client::HistoryRecord::setCost(double cost) noexcept { cost_ = cost; }
void Client::HistoryRecord::setStatus(std::string status) { status_.swap(status); }

Client::Client(std::string id, std::string name, std::string contact)
    : id_(std::move(id)), name_(std::move(name)), contact_(std::move(contact)) {}

const std::string& Client::getId() const noexcept { return id_; }
const std::string& Client::getName() const noexcept { return name_; }
const std::string& Client::getContact() const noexcept { return contact_; }
const std::vector<Client::HistoryRecord>& Client::getHistory() const noexcept { return history_; }

void Client::updateDetails(std::string name, std::string contact) {
    name_.swap(name);
    contact_.swap(contact);
}

void Client::addHistoryRecord(HistoryRecord record) {
    history_.push_back(std::move(record));
}

Client::HistoryRecord* Client::findHistoryRecord(const std::string& rentalId) noexcept {
    for (auto& record : history_) {
        if (record.getRentalId() == rentalId) return &record;
    }
    return nullptr;
}

const Client::HistoryRecord* Client::findHistoryRecord(const std::string& rentalId) const noexcept {
    for (const auto& record : history_) {
        if (record.getRentalId() == rentalId) return &record;
    }
    return nullptr;
}

bool Client::removeHistoryRecord(const std::string& rentalId) {
    for (auto it = history_.begin(); it != history_.end(); ++it) {
        if (it->getRentalId() == rentalId) {
            history_.erase(it);
            return true;
        }
    }
    return false;
}
