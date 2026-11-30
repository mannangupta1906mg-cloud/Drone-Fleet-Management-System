#include "MissionManager.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

MissionManager::MissionManager() : nextSequence_(0) {}

bool MissionManager::HigherPriorityFirst::operator()(
    const PriorityEntry& left, const PriorityEntry& right) const {
    if (left.priority != right.priority) {
        return left.priority < right.priority;
    }
    return left.sequence > right.sequence;
}

void MissionManager::enqueuePending(const Mission& mission) {
    normalMissions_.push(mission.getId());
}

bool MissionManager::addMission(const Mission& mission) {
    if (missionIndex_.find(mission.getId()) != missionIndex_.end()) {
        return false;
    }
    missionIndex_[mission.getId()] = missions_.size();
    missions_.push_back(mission);
    enqueuePending(missions_.back());
    return true;
}

Mission* MissionManager::findMission(const std::string& id) {
    std::unordered_map<std::string, std::size_t>::iterator it =
        missionIndex_.find(id);
    return it == missionIndex_.end() ? NULL : &missions_[it->second];
}

const Mission* MissionManager::findMission(const std::string& id) const {
    std::unordered_map<std::string, std::size_t>::const_iterator it =
        missionIndex_.find(id);
    return it == missionIndex_.end() ? NULL : &missions_[it->second];
}

const std::vector<Mission>& MissionManager::getMissions() const {
    return missions_;
}

Mission* MissionManager::takeNextPending() {
    while (!normalMissions_.empty()) {
        const std::string id = normalMissions_.front();
        normalMissions_.pop();
        Mission* mission = findMission(id);
        if (mission != NULL && mission->getStatus() == "PENDING") {
            urgentMissions_.push(PriorityEntry{
                mission->getPriority(), nextSequence_++, id});
        }
    }
    while (!urgentMissions_.empty()) {
        const PriorityEntry entry = urgentMissions_.top();
        urgentMissions_.pop();
        Mission* mission = findMission(entry.missionId);
        if (mission != NULL && mission->getStatus() == "PENDING") {
            return mission;
        }
    }
    return NULL;
}

void MissionManager::returnToPending(const std::string& id) {
    Mission* mission = findMission(id);
    if (mission != NULL && mission->getStatus() == "PENDING") {
        enqueuePending(*mission);
    }
}

std::vector<std::string> MissionManager::prioritizedPendingIds() const {
    std::vector<std::string> result;
    std::priority_queue<PriorityEntry, std::vector<PriorityEntry>,
                        HigherPriorityFirst> urgentCopy = urgentMissions_;
    std::queue<std::string> normalCopy = normalMissions_;
    unsigned long sequence = nextSequence_;
    while (!normalCopy.empty()) {
        const std::string id = normalCopy.front();
        normalCopy.pop();
        const Mission* mission = findMission(id);
        if (mission != NULL && mission->getStatus() == "PENDING") {
            urgentCopy.push(PriorityEntry{
                mission->getPriority(), sequence++, id});
        }
    }
    while (!urgentCopy.empty()) {
        const PriorityEntry entry = urgentCopy.top();
        urgentCopy.pop();
        const Mission* mission = findMission(entry.missionId);
        if (mission != NULL && mission->getStatus() == "PENDING") {
            result.push_back(entry.missionId);
        }
    }
    return result;
}

std::size_t MissionManager::totalMissions() const { return missions_.size(); }

std::size_t MissionManager::pendingMissions() const {
    std::size_t count = 0;
    for (std::vector<Mission>::const_iterator it = missions_.begin();
         it != missions_.end(); ++it) {
        if (it->getStatus() == "PENDING") {
            ++count;
        }
    }
    return count;
}

std::size_t MissionManager::completedMissions() const {
    std::size_t count = 0;
    for (std::vector<Mission>::const_iterator it = missions_.begin();
         it != missions_.end(); ++it) {
        if (it->getStatus() == "COMPLETED") {
            ++count;
        }
    }
    return count;
}

void MissionManager::displayMissions() const {
    if (missions_.empty()) {
        std::cout << "No missions are registered.\n";
        return;
    }
    const std::string border =
        "+--------+--------------+--------+--------+----------+----------+"
        "--------------+------------+";
    std::cout << border << '\n'
              << "| " << std::left << std::setw(6) << "ID"
              << " | " << std::setw(12) << "TYPE"
              << " | " << std::setw(6) << "SOURCE"
              << " | " << std::setw(6) << "DEST"
              << " | " << std::setw(8) << "PRIORITY"
              << " | " << std::setw(8) << "REQ. BAT"
              << " | " << std::setw(12) << "CAPABILITY"
              << " | " << std::setw(10) << "STATUS" << " |\n"
              << border << '\n';
    for (std::vector<Mission>::const_iterator it = missions_.begin();
         it != missions_.end(); ++it) {
        it->display();
    }
    std::cout << border << '\n';
}

void MissionManager::sortByPriority() {
    // std::sort: O(n log n) comparisons, O(log n) auxiliary stack space.
    std::sort(missions_.begin(), missions_.end(),
              [](const Mission& left, const Mission& right) {
                  if (left.getPriority() != right.getPriority()) {
                      return left.getPriority() > right.getPriority();
                  }
                  return left.getId() < right.getId();
              });
    missionIndex_.clear();
    for (std::size_t i = 0; i < missions_.size(); ++i) {
        missionIndex_[missions_[i].getId()] = i;
    }
}
