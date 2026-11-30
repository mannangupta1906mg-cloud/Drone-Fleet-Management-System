#include "Drone.h"

#include <iomanip>
#include <iostream>

Drone::Drone(const std::string& id, const std::string& name,
             const std::string& location, int battery,
             const std::vector<std::string>& capabilities)
    : id_(id), name_(name), location_(location), battery_(battery),
      status_("AVAILABLE"), capabilities_(capabilities) {}

const std::string& Drone::getId() const { return id_; }
const std::string& Drone::getName() const { return name_; }
const std::string& Drone::getLocation() const { return location_; }
int Drone::getBattery() const { return battery_; }
const std::string& Drone::getStatus() const { return status_; }
const std::vector<std::string>& Drone::getCapabilities() const {
    return capabilities_;
}

bool Drone::hasCapability(const std::string& capability) const {
    for (std::vector<std::string>::const_iterator it = capabilities_.begin();
         it != capabilities_.end(); ++it) {
        if (*it == capability) {
            return true;
        }
    }
    return false;
}

bool Drone::isAvailable() const { return status_ == "AVAILABLE"; }
void Drone::setStatus(const std::string& status) { status_ = status; }

bool Drone::updateBattery(int battery) {
    if (battery < 0 || battery > 100) {
        return false;
    }
    battery_ = battery;
    return true;
}

void Drone::updateLocation(const std::string& location) {
    location_ = location;
}

std::string Drone::capabilitiesText() const {
    std::string result;
    for (std::vector<std::string>::const_iterator it = capabilities_.begin();
         it != capabilities_.end(); ++it) {
        if (it != capabilities_.begin()) {
            result += ", ";
        }
        result += *it;
    }
    return result.empty() ? "-" : result;
}

void Drone::display() const {
    std::cout << "| " << std::left << std::setw(6) << id_ << " | "
              << std::setw(16) << name_ << " | " << std::setw(12) << location_
              << " | " << std::setw(9) << (std::to_string(battery_) + "%")
              << " | " << std::setw(15) << status_ << " | "
              << std::setw(20) << capabilitiesText() << " |\n";
}
