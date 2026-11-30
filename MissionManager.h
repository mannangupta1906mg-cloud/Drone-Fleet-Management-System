#ifndef MISSION_MANAGER_H
#define MISSION_MANAGER_H

#include "Mission.h"

#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

class MissionManager {
public:
    MissionManager();
    bool addMission(const Mission& mission);
    Mission* findMission(const std::string& id);
    const Mission* findMission(const std::string& id) const;
    const std::vector<Mission>& getMissions() const;
    Mission* takeNextPending();
    void returnToPending(const std::string& id);
    std::vector<std::string> prioritizedPendingIds() const;
    std::size_t totalMissions() const;
    std::size_t pendingMissions() const;
    std::size_t completedMissions() const;
    void displayMissions() const;
    void sortByPriority();

private:
    struct PriorityEntry {
        int priority;
        unsigned long sequence;
        std::string missionId;
    };
    struct HigherPriorityFirst {
        bool operator()(const PriorityEntry& left,
                        const PriorityEntry& right) const;
    };

    void enqueuePending(const Mission& mission);

    std::vector<Mission> missions_;
    // Average O(1) ID lookup using hashing.
    std::unordered_map<std::string, std::size_t> missionIndex_;
    // Pending missions enter this FIFO queue before the scheduler evaluates them.
    std::queue<std::string> normalMissions_;
    // The max-heap guarantees that every higher-priority mission runs first.
    std::priority_queue<PriorityEntry, std::vector<PriorityEntry>,
                        HigherPriorityFirst> urgentMissions_;
    unsigned long nextSequence_;
};

#endif
