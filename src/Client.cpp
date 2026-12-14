#include "Client.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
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
    : id_(std::move(id)), name_(std::move(name)), contact_(std::move(contact)) {
    if (id_.empty() || name_.empty())
        throw std::invalid_argument("Klient musi mieć ID i nazwę.");
}

const std::string& Client::getId() const noexcept { return id_; }
const std::string& Client::getName() const noexcept { return name_; }
const std::string& Client::getContact() const noexcept { return contact_; }
const std::vector<Client::HistoryRecord>& Client::getHistory() const noexcept { return history_; }

void Client::updateDetails(std::string name, std::string contact) {
    if (name.empty()) throw std::invalid_argument("Nazwa klienta nie może być pusta.");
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

std::string Client::serialize() const {
    std::ostringstream out;
    out << "CLIENT " << std::quoted(id_) << ' ' << std::quoted(name_) << ' '
        << std::quoted(contact_) << ' ' << history_.size();
    for (const auto& record : history_) {
        out << ' ' << std::quoted(record.getRentalId())
            << ' ' << std::quoted(record.getAssetId())
            << ' ' << std::quoted(record.getDate())
            << ' ' << record.getCost()
            << ' ' << std::quoted(record.getStatus());
    }
    return out.str();
}

void Client::deserialize(const std::string& line) {
    std::istringstream in(line);
    std::string type;
    std::string loadedId;
    std::string loadedName;
    std::string loadedContact;
    std::size_t historyCount = 0;
    in >> type >> std::quoted(loadedId) >> std::quoted(loadedName)
       >> std::quoted(loadedContact) >> historyCount;
    if (!in || type != "CLIENT" || loadedId.empty() || loadedName.empty())
        throw std::runtime_error("Niepoprawny rekord klienta.");

    std::vector<HistoryRecord> loadedHistory;
    for (std::size_t i = 0; i < historyCount; ++i) {
        std::string rentalId;
        std::string assetId;
        std::string date;
        std::string status;
        double cost = 0.0;
        in >> std::quoted(rentalId) >> std::quoted(assetId) >> std::quoted(date)
           >> cost >> std::quoted(status);
        if (!in || rentalId.empty() || assetId.empty() || !std::isfinite(cost) || cost < 0.0)
            throw std::runtime_error("Niepoprawny wpis historii klienta.");
        loadedHistory.emplace_back(rentalId, assetId, date, cost, status);
    }
    in >> std::ws;
    if (!in.eof()) throw std::runtime_error("Nadmiarowe dane w rekordzie klienta.");

    id_.swap(loadedId);
    name_.swap(loadedName);
    contact_.swap(loadedContact);
    history_.swap(loadedHistory);
}
