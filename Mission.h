#ifndef MISSION_H
#define MISSION_H

#include <string>

class Mission {
public:
    Mission(const std::string& id, const std::string& type,
            const std::string& source, const std::string& destination,
            int priority, int requiredBattery,
            const std::string& requiredCapability);

    const std::string& getId() const;
    const std::string& getType() const;
    const std::string& getSource() const;
    const std::string& getDestination() const;
    int getPriority() const;
    int getRequiredBattery() const;
    const std::string& getRequiredCapability() const;
    const std::string& getStatus() const;
    void setStatus(const std::string& status);
    void display() const;

private:
    std::string id_;
    std::string type_;
    std::string source_;
    std::string destination_;
    int priority_;
    int requiredBattery_;
    std::string requiredCapability_;
    std::string status_;
};

#endif
