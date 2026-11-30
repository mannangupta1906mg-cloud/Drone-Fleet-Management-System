#include "Mission.h"

#include <iomanip>
#include <iostream>

Mission::Mission(const std::string& id, const std::string& type,
                 const std::string& source, const std::string& destination,
                 int priority, int requiredBattery,
                 const std::string& requiredCapability)
    : id_(id), type_(type), source_(source), destination_(destination),
      priority_(priority), requiredBattery_(requiredBattery),
      requiredCapability_(requiredCapability), status_("PENDING") {}

const std::string& Mission::getId() const { return id_; }
const std::string& Mission::getType() const { return type_; }
const std::string& Mission::getSource() const { return source_; }
const std::string& Mission::getDestination() const { return destination_; }
int Mission::getPriority() const { return priority_; }
int Mission::getRequiredBattery() const { return requiredBattery_; }
const std::string& Mission::getRequiredCapability() const {
    return requiredCapability_;
}
const std::string& Mission::getStatus() const { return status_; }
void Mission::setStatus(const std::string& status) { status_ = status; }

void Mission::display() const {
    std::cout << "| " << std::left << std::setw(6) << id_ << " | "
              << std::setw(12) << type_ << " | " << std::setw(6) << source_
              << " | " << std::setw(6) << destination_ << " | "
              << std::setw(8) << priority_ << " | "
              << std::setw(8) << (std::to_string(requiredBattery_) + "%")
              << " | " << std::setw(12) << requiredCapability_ << " | "
              << std::setw(10) << status_ << " |\n";
}
