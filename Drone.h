#ifndef DRONE_H
#define DRONE_H

#include <string>
#include <vector>

class Drone {
public:
    Drone(const std::string& id, const std::string& name,
          const std::string& location, int battery,
          const std::vector<std::string>& capabilities);

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getLocation() const;
    int getBattery() const;
    const std::string& getStatus() const;
    const std::vector<std::string>& getCapabilities() const;
    bool hasCapability(const std::string& capability) const;
    bool isAvailable() const;

    void setStatus(const std::string& status);
    bool updateBattery(int battery);
    void updateLocation(const std::string& location);
    void display() const;
    std::string capabilitiesText() const;

private:
    std::string id_;
    std::string name_;
    std::string location_;
    int battery_;
    std::string status_;
    std::vector<std::string> capabilities_;
};

#endif
