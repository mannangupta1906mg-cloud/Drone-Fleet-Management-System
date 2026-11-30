#include "Fleet.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

bool Fleet::addDrone(const Drone& drone) {
    if (droneIndex_.find(drone.getId()) != droneIndex_.end()) {
        return false;
    }
    droneIndex_[drone.getId()] = drones_.size();
    drones_.push_back(drone);
    return true;
}

Drone* Fleet::findDrone(const std::string& id) {
    std::unordered_map<std::string, std::size_t>::iterator it =
        droneIndex_.find(id);
    return it == droneIndex_.end() ? NULL : &drones_[it->second];
}

const Drone* Fleet::findDrone(const std::string& id) const {
    std::unordered_map<std::string, std::size_t>::const_iterator it =
        droneIndex_.find(id);
    return it == droneIndex_.end() ? NULL : &drones_[it->second];
}

const std::vector<Drone>& Fleet::getDrones() const { return drones_; }

bool Fleet::assignDrone(const std::string& id) {
    Drone* drone = findDrone(id);
    if (drone == NULL || !drone->isAvailable()) {
        return false;
    }
    drone->setStatus("ASSIGNED");
    return true;
}

bool Fleet::startMission(const std::string& id) {
    Drone* drone = findDrone(id);
    if (drone == NULL || drone->getStatus() != "ASSIGNED") {
        return false;
    }
    drone->setStatus("IN MISSION");
    return true;
}

bool Fleet::finishMission(const std::string& id, const std::string& location,
                          int batteryUsed) {
    Drone* drone = findDrone(id);
    if (drone == NULL || drone->getStatus() != "IN MISSION" ||
        batteryUsed < 0 || batteryUsed > drone->getBattery()) {
        return false;
    }
    drone->updateLocation(location);
    drone->updateBattery(drone->getBattery() - batteryUsed);
    drone->setStatus("AVAILABLE");
    return true;
}

std::size_t Fleet::totalDrones() const { return drones_.size(); }

std::size_t Fleet::availableDrones() const {
    std::size_t count = 0;
    for (std::vector<Drone>::const_iterator it = drones_.begin();
         it != drones_.end(); ++it) {
        if (it->getStatus() == "AVAILABLE") {
            ++count;
        }
    }
    return count;
}

std::size_t Fleet::dronesInMission() const {
    std::size_t count = 0;
    for (std::vector<Drone>::const_iterator it = drones_.begin();
         it != drones_.end(); ++it) {
        if (it->getStatus() == "IN MISSION") {
            ++count;
        }
    }
    return count;
}

void Fleet::displayDrones() const {
    if (drones_.empty()) {
        std::cout << "No drones are registered.\n";
        return;
    }
    const std::string border =
        "+--------+------------------+--------------+-----------+"
        "-----------------+----------------------+";
    std::cout << border << '\n'
              << "| " << std::left << std::setw(6) << "ID"
              << " | " << std::setw(16) << "NAME"
              << " | " << std::setw(12) << "LOCATION"
              << " | " << std::setw(9) << "BATTERY"
              << " | " << std::setw(15) << "STATUS"
              << " | " << std::setw(20) << "CAPABILITIES" << " |\n"
              << border << '\n';
    for (std::vector<Drone>::const_iterator it = drones_.begin();
         it != drones_.end(); ++it) {
        it->display();
    }
    std::cout << border << '\n';
}

void Fleet::displayFleetStatus() const {
    displayDrones();
}

void Fleet::sortByBattery() {
    // std::sort: O(n log n) comparisons, O(log n) auxiliary stack space.
    std::sort(drones_.begin(), drones_.end(),
              [](const Drone& left, const Drone& right) {
                  if (left.getBattery() != right.getBattery()) {
                      return left.getBattery() > right.getBattery();
                  }
                  return left.getId() < right.getId();
              });
    for (std::size_t i = 0; i < drones_.size(); ++i) {
        droneIndex_[drones_[i].getId()] = i;
    }
}
