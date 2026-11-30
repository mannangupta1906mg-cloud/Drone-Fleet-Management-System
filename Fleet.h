#ifndef FLEET_H
#define FLEET_H

#include "Drone.h"

#include <string>
#include <unordered_map>
#include <vector>

class Fleet {
public:
    bool addDrone(const Drone& drone);
    Drone* findDrone(const std::string& id);
    const Drone* findDrone(const std::string& id) const;
    const std::vector<Drone>& getDrones() const;
    bool assignDrone(const std::string& id);
    bool startMission(const std::string& id);
    bool finishMission(const std::string& id, const std::string& location,
                       int batteryUsed);
    std::size_t totalDrones() const;
    std::size_t availableDrones() const;
    std::size_t dronesInMission() const;
    void displayDrones() const;
    void displayFleetStatus() const;
    void sortByBattery();

private:
    std::vector<Drone> drones_;
    // Average O(1) lookup; vector insertion/erase-order maintenance is O(n).
    std::unordered_map<std::string, std::size_t> droneIndex_;
};

#endif
