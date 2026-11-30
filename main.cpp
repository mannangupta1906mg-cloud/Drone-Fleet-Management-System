#include "Drone.h"
#include "Fleet.h"
#include "Graph.h"
#include "Mission.h"
#include "MissionManager.h"
#include "Routing.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

const std::string LINE(62, '=');
const std::string SECTION(62, '-');

std::string upperCase(std::string value) {
    for (std::string::iterator it = value.begin(); it != value.end(); ++it) {
        *it = static_cast<char>(std::toupper(static_cast<unsigned char>(*it)));
    }
    return value;
}

bool readText(const std::string& prompt, std::string& value) {
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, value)) {
            return false;
        }
        const std::size_t first = value.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            const std::size_t last = value.find_last_not_of(" \t\r\n");
            value = value.substr(first, last - first + 1);
            return true;
        }
        std::cout << "[!] Invalid input. Please enter a valid value.\n";
    }
}

bool readInteger(const std::string& prompt, int minimum, int maximum, int& value) {
    while (true) {
        std::string input;
        if (!readText(prompt, input)) {
            return false;
        }
        std::stringstream parser(input);
        int parsed;
        char extra;
        if ((parser >> parsed) && !(parser >> extra) &&
            parsed >= minimum && parsed <= maximum) {
            value = parsed;
            return true;
        }
        std::cout << "[!] Invalid input. Please enter a whole number from "
                  << minimum << " to " << maximum << ".\n";
    }
}

void printSection(const std::string& title) {
    std::cout << '\n' << '+' << SECTION << "+\n| "
              << std::left << std::setw(60) << title << " |\n+"
              << SECTION << "+\n";
}

void pauseForContinue() {
    std::cout << "\nPress Enter to continue...";
    std::string ignored;
    std::getline(std::cin, ignored);
}

void printMenu(const std::string& title,
               const std::vector<std::string>& options) {
    printSection(title);
    for (std::size_t i = 0; i < options.size(); ++i) {
        std::cout << '[' << i + 1 << "] " << options[i] << '\n';
    }
    std::cout << "[0] Back\n";
}

void printTraversal(const std::vector<std::string>& traversal) {
    if (traversal.empty()) {
        std::cout << "No traversal available. Check the starting location.\n";
        return;
    }
    for (std::size_t i = 0; i < traversal.size(); ++i) {
        if (i != 0) {
            std::cout << " -> ";
        }
        std::cout << traversal[i];
    }
    std::cout << '\n';
}

void printPath(const Graph::PathResult& path) {
    if (!path.reachable) {
        std::cout << "[!] Destination is unreachable.\n";
        return;
    }
    std::cout << "Path: ";
    printTraversal(path.path);
    std::cout << "Total Distance: " << path.distance << " units\n";
}

void printDroneRecord(const Drone& drone) {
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
    drone.display();
    std::cout << border << '\n';
}

void printMissionRecord(const Mission& mission) {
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
    mission.display();
    std::cout << border << '\n';
}

void loadDemoData(Graph& graph, Fleet& fleet, MissionManager& missions) {
    const char* locations[] = {"A", "B", "C", "D", "E", "F"};
    for (std::size_t i = 0; i < sizeof(locations) / sizeof(locations[0]); ++i) {
        graph.addLocation(locations[i]);
    }
    graph.addRoute("A", "B", 4);
    graph.addRoute("A", "C", 2);
    graph.addRoute("B", "C", 1);
    graph.addRoute("B", "D", 5);
    graph.addRoute("C", "D", 8);
    graph.addRoute("C", "E", 10);
    graph.addRoute("D", "E", 2);
    graph.addRoute("D", "F", 6);
    graph.addRoute("E", "F", 3);

    fleet.addDrone(Drone("D1", "Falcon", "A", 90,
                         std::vector<std::string>(1, "DELIVERY")));
    fleet.addDrone(Drone("D2", "Eagle", "C", 70,
                         std::vector<std::string>(1, "SURVEILLANCE")));
    fleet.addDrone(Drone("D3", "Hawk", "B", 45,
                         std::vector<std::string>(1, "DELIVERY")));

    missions.addMission(Mission("M1", "DELIVERY", "A", "F", 8, 40,
                                "DELIVERY"));
    missions.addMission(Mission("M2", "SURVEILLANCE", "C", "E", 10, 50,
                                "SURVEILLANCE"));
    missions.addMission(Mission("M3", "DELIVERY", "B", "D", 5, 35,
                                "DELIVERY"));
}

void showDashboard(const Fleet& fleet, const MissionManager& missions,
                   const Graph& graph) {
    const std::size_t assigned =
        fleet.totalDrones() - fleet.availableDrones() - fleet.dronesInMission();
    printSection("FLEET OPERATIONS DASHBOARD");
    std::cout << "| " << std::left << std::setw(21) << "Total Drones"
              << ": " << std::setw(38) << fleet.totalDrones() << "|\n"
              << "| " << std::setw(21) << "Available Drones"
              << ": " << std::setw(38) << fleet.availableDrones() << "|\n"
              << "| " << std::setw(21) << "Assigned Drones"
              << ": " << std::setw(38) << assigned << "|\n"
              << "| " << std::setw(21) << "In Mission"
              << ": " << std::setw(38) << fleet.dronesInMission() << "|\n"
              << "| " << std::setw(21) << "Pending Missions"
              << ": " << std::setw(38) << missions.pendingMissions() << "|\n"
              << "| " << std::setw(21) << "Completed Missions"
              << ": " << std::setw(38) << missions.completedMissions() << "|\n"
              << "| " << std::setw(21) << "Locations"
              << ": " << std::setw(38) << graph.locationCount() << "|\n"
              << "| " << std::setw(21) << "Routes"
              << ": " << std::setw(38) << graph.routeCount() << "|\n"
              << '+' << SECTION << "+\n";
}

void showMenu() {
    printSection("MAIN MENU");
    std::cout << "[1] Drone Management\n"
              << "[2] Mission Management\n"
              << "[3] Location & Route Management\n"
              << "[4] Graph Algorithms\n"
              << "[5] Mission Prioritization\n"
              << "[6] Drone Assignment\n"
              << "[7] Route Planning\n"
              << "[8] Mission Execution\n"
              << "[9] Fleet Status\n"
              << "[10] Search & Sort\n"
              << "[11] Demo / Test Scenarios\n"
              << "[0] Exit\n"
              << '+' << SECTION << "+\n";
}

bool addDrone(Fleet& fleet, const Graph& graph) {
    std::string id, name, location, capabilityInput;
    int battery;
    if (!readText("Enter Drone ID: ", id) ||
        !readText("Enter Drone Name: ", name) ||
        !readText("Enter Current Location: ", location) ||
        !readInteger("Enter Battery Percentage (0-100): ", 0, 100, battery) ||
        !readText("Enter Capability (comma-separated): ", capabilityInput)) {
        return false;
    }
    if (fleet.findDrone(id) != NULL) {
        std::cout << "[!] Drone ID already exists.\n";
        return true;
    }
    if (!graph.hasLocation(location)) {
        std::cout << "[!] Location '" << location
                  << "' does not exist. Add it to the graph first.\n";
        return true;
    }
    std::vector<std::string> capabilities;
    std::stringstream parser(capabilityInput);
    std::string capability;
    while (std::getline(parser, capability, ',')) {
        const std::size_t first = capability.find_first_not_of(" \t");
        const std::size_t last = capability.find_last_not_of(" \t");
        if (first != std::string::npos) {
            capability = capability.substr(first, last - first + 1);
            capability = upperCase(capability);
            if (std::find(capabilities.begin(), capabilities.end(), capability) ==
                capabilities.end()) {
                capabilities.push_back(capability);
            }
        }
    }
    if (capabilities.empty()) {
        std::cout << "[!] Enter at least one capability.\n";
        return true;
    }
    fleet.addDrone(Drone(id, name, location, battery, capabilities));
    std::cout << "[✓] Drone added successfully.\n";
    return true;
}

bool addMission(MissionManager& missions, const Graph& graph) {
    std::string id, type, source, destination, capability;
    int priority, battery;
    if (!readText("Mission ID: ", id) ||
        !readText("Mission type: ", type) ||
        !readText("Source location: ", source) ||
        !readText("Destination location: ", destination) ||
        !readInteger("Priority (1-10): ", 1, 10, priority) ||
        !readInteger("Required minimum battery (0-100): ", 0, 100, battery) ||
        !readText("Required capability: ", capability)) {
        return false;
    }
    if (missions.findMission(id) != NULL) {
        std::cout << "[!] Mission ID already exists.\n";
        return true;
    }
    if (!graph.hasLocation(source) || !graph.hasLocation(destination)) {
        std::cout << "[!] Source and destination must both exist in the graph.\n";
        return true;
    }
    missions.addMission(Mission(id, upperCase(type), source, destination,
                                priority, battery, upperCase(capability)));
    std::cout << "[✓] Mission added successfully.\n";
    return true;
}

bool assignMission(Mission& mission, Fleet& fleet, const Graph& graph,
                   std::unordered_map<std::string, std::string>& assignments) {
    const Routing routing(graph);
    printSection("MISSION ASSIGNMENT");
    std::cout << "Mission         : " << mission.getId() << '\n'
              << "Type            : " << mission.getType() << '\n'
              << "Priority        : " << mission.getPriority() << '\n'
              << "Source          : " << mission.getSource() << '\n'
              << "Destination     : " << mission.getDestination() << '\n'
              << "Required Battery: " << mission.getRequiredBattery() << "%\n"
              << "Required Capability: "
              << mission.getRequiredCapability() << "\n\n"
              << "Checking available drones...\n";
    bool rejectedCandidate = false;
    for (std::vector<Drone>::const_iterator it = fleet.getDrones().begin();
         it != fleet.getDrones().end(); ++it) {
        const Drone* drone = fleet.findDrone(it->getId());
        if (!drone->isAvailable()) {
            std::cout << "[✗] " << drone->getId() << " - Not available ("
                      << drone->getStatus() << ").\n";
            rejectedCandidate = true;
            continue;
        }
        if (drone->getBattery() < mission.getRequiredBattery()) {
            std::cout << "[✗] " << drone->getId() << " - Insufficient battery ("
                      << drone->getBattery() << "%; requires "
                      << mission.getRequiredBattery() << "%).\n";
            rejectedCandidate = true;
            continue;
        }
        if (!drone->hasCapability(mission.getRequiredCapability())) {
            std::cout << "[✗] " << drone->getId()
                      << " - Required capability not available ("
                      << mission.getRequiredCapability() << ").\n";
            rejectedCandidate = true;
            continue;
        }
        const Graph::PathResult path =
            routing.findShortestRoute(drone->getLocation(),
                                      mission.getDestination());
        if (!path.reachable) {
            std::cout << "[✗] " << drone->getId()
                      << " - Destination is unreachable from "
                      << drone->getLocation() << ".\n";
            rejectedCandidate = true;
            continue;
        }
        // Simulation model: consume 1 percentage point per 5 distance units.
        const int batteryUse = (path.distance + 4) / 5;
        if (drone->getBattery() < batteryUse) {
            std::cout << "[✗] " << drone->getId()
                      << " - Insufficient battery for the calculated route.\n";
            rejectedCandidate = true;
            continue;
        }
        if (!fleet.assignDrone(drone->getId())) {
            std::cout << "[!] Could not reserve drone " << drone->getId()
                      << ".\n";
            continue;
        }
        std::cout << "[✓] " << drone->getId()
                  << " - Available, battery and capability matched.\n";
        mission.setStatus("ASSIGNED");
        assignments[mission.getId()] = drone->getId();
        std::cout << "\nSelected Drone : " << drone->getId() << " ("
                  << drone->getName() << ")\n"
                  << "[✓] Mission assigned successfully.\n";
        return true;
    }
    if (!rejectedCandidate) {
        std::cout << "[!] No drones are registered.\n";
    }
    std::cout << "[!] No suitable drone found. Mission remains pending.\n";
    return false;
}

bool assignNextMission(MissionManager& missions, Fleet& fleet,
                       const Graph& graph,
                       std::unordered_map<std::string, std::string>& assignments) {
    Mission* mission = missions.takeNextPending();
    if (mission == NULL) {
        std::cout << "[!] There are no pending missions.\n";
        return true;
    }
    std::cout << "Selected highest-priority pending mission: "
              << mission->getId() << " (priority " << mission->getPriority()
              << ").\n";
    if (!assignMission(*mission, fleet, graph, assignments)) {
        missions.returnToPending(mission->getId());
    }
    return true;
}

bool executeMission(MissionManager& missions, Fleet& fleet, const Graph& graph,
                    std::unordered_map<std::string, std::string>& assignments) {
    Mission* mission = NULL;
    for (std::vector<Mission>::const_iterator it = missions.getMissions().begin();
         it != missions.getMissions().end(); ++it) {
        if (it->getStatus() == "ASSIGNED") {
            mission = missions.findMission(it->getId());
            break;
        }
    }
    if (mission == NULL) {
        mission = missions.takeNextPending();
        if (mission == NULL) {
            std::cout << "There are no assigned or pending missions to execute.\n";
            return true;
        }
        std::cout << "No mission was pre-assigned; selecting " << mission->getId()
                  << " (priority " << mission->getPriority() << ").\n";
        if (!assignMission(*mission, fleet, graph, assignments)) {
            missions.returnToPending(mission->getId());
            return true;
        }
    }

    std::unordered_map<std::string, std::string>::const_iterator assigned =
        assignments.find(mission->getId());
    if (assigned == assignments.end()) {
        std::cout << "[!] Mission assignment record is missing.\n";
        return true;
    }
    const std::string droneId = assigned->second;
    Drone* drone = fleet.findDrone(droneId);
    if (drone == NULL) {
        std::cout << "[!] Assigned drone no longer exists.\n";
        return true;
    }
    const Graph::PathResult path =
        Routing(graph).findShortestRoute(drone->getLocation(),
                                         mission->getDestination());
    if (!path.reachable) {
        std::cout << "[!] The assigned drone no longer has a route. "
                  << "Mission returned to pending.\n";
        drone->setStatus("AVAILABLE");
        mission->setStatus("PENDING");
        assignments.erase(mission->getId());
        missions.returnToPending(mission->getId());
        return true;
    }

    const int batteryUse = (path.distance + 4) / 5;
    if (batteryUse > drone->getBattery()) {
        std::cout << "[!] The drone no longer has enough battery. "
                  << "Mission returned to pending.\n";
        drone->setStatus("AVAILABLE");
        mission->setStatus("PENDING");
        assignments.erase(mission->getId());
        missions.returnToPending(mission->getId());
        return true;
    }
    std::cout << "\nExecuting mission " << mission->getId() << " with drone "
              << droneId << ".\n";
    printPath(path);
    std::cout << "Estimated simulated battery use: " << batteryUse << "%\n";
    if (!fleet.startMission(droneId)) {
        std::cout << "[!] Could not change drone status to IN MISSION.\n";
        return true;
    }
    mission->setStatus("IN PROGRESS");
    std::cout << "Drone status: IN MISSION. Simulating mission completion...\n";
    if (!fleet.finishMission(droneId, mission->getDestination(), batteryUse)) {
        std::cout << "[!] Could not update the drone after the simulation.\n";
        return true;
    }
    mission->setStatus("COMPLETED");
    assignments.erase(mission->getId());
    std::cout << "[✓] Mission completed successfully. Drone " << droneId
              << " is AVAILABLE at " << drone->getLocation() << " with "
              << drone->getBattery() << "% battery.\n";
    return true;
}

}  // namespace

int main() {
    Graph graph;
    Fleet fleet;
    MissionManager missions;
    std::unordered_map<std::string, std::string> assignments;
    loadDemoData(graph, fleet, missions);

    std::cout << '\n' << LINE
              << "\n    Fleet Operations • Mission Control • Routing\n"
              << LINE << "\n[1] Continue to Dashboard\n"
              << "[0] Exit\n";
    int choice = 0;
    if (!readInteger("Select an option: ", 0, 1, choice) || choice == 0) {
        std::cout << "Goodbye. No physical drones are controlled.\n";
        return 0;
    }

    while (true) {
        showDashboard(fleet, missions, graph);
        showMenu();
        if (!readInteger("Select an option: ", 0, 11, choice)) {
            std::cout << "\nInput closed. Exiting safely.\n";
            break;
        }
        if (choice == 0) {
            std::cout << "Goodbye. Simulation ended; no physical drones were "
                      << "controlled.\n";
            break;
        }

        bool continueRunning = true;
        switch (choice) {
        case 1: {
            int action = 0;
            while (true) {
                printMenu("DRONE MANAGEMENT",
                          std::vector<std::string>{"Add Drone", "View Drones",
                                                   "Search Drone by ID",
                                                   "Sort by Battery"});
                if (!readInteger("Select an option: ", 0, 4, action)) {
                    continueRunning = false;
                    break;
                }
                if (action == 0) break;
                if (action == 1) {
                    continueRunning = addDrone(fleet, graph);
                } else if (action == 2) {
                    fleet.displayDrones();
                } else if (action == 3) {
                    std::string id;
                    if (!readText("Enter Drone ID: ", id)) {
                        continueRunning = false;
                        break;
                    }
                    const Drone* drone = fleet.findDrone(id);
                    if (drone == NULL) {
                        std::cout << "[!] Drone not found.\n";
                    } else {
                        std::cout << "Drone found:\n";
                        printDroneRecord(*drone);
                    }
                } else {
                    fleet.sortByBattery();
                    std::cout << "[✓] Drones sorted by battery (highest first).\n";
                    fleet.displayDrones();
                }
                if (!continueRunning) break;
                pauseForContinue();
            }
            break;
        }
        case 2: {
            int action = 0;
            while (true) {
                printMenu("MISSION MANAGEMENT",
                          std::vector<std::string>{"Add Mission", "View Missions",
                                                   "Search Mission by ID",
                                                   "Sort by Priority"});
                if (!readInteger("Select an option: ", 0, 4, action)) {
                    continueRunning = false;
                    break;
                }
                if (action == 0) break;
                if (action == 1) {
                    continueRunning = addMission(missions, graph);
                } else if (action == 2) {
                    missions.displayMissions();
                } else if (action == 3) {
                    std::string id;
                    if (!readText("Enter Mission ID: ", id)) {
                        continueRunning = false;
                        break;
                    }
                    const Mission* mission = missions.findMission(id);
                    if (mission == NULL) {
                        std::cout << "[!] Mission not found.\n";
                    } else {
                        std::cout << "Mission found:\n";
                        printMissionRecord(*mission);
                    }
                } else {
                    missions.sortByPriority();
                    std::cout << "[✓] Missions sorted by priority (highest first).\n";
                    missions.displayMissions();
                }
                if (!continueRunning) break;
                pauseForContinue();
            }
            break;
        }
        case 3: {
            int action = 0;
            while (true) {
                printMenu("LOCATION & ROUTE MANAGEMENT",
                          std::vector<std::string>{"Add Location", "Add Route",
                                                   "View Location Graph"});
                if (!readInteger("Select an option: ", 0, 3, action)) {
                    continueRunning = false;
                    break;
                }
                if (action == 0) break;
                if (action == 1) {
                    std::string location;
                    if (!readText("Enter Location: ", location)) {
                        continueRunning = false;
                        break;
                    }
                    if (graph.addLocation(location)) {
                        std::cout << "[✓] Location added successfully.\n";
                    } else {
                        std::cout << "[!] Location already exists.\n";
                    }
                } else if (action == 2) {
                    std::string from, to;
                    int distance;
                    if (!readText("Enter Route Source: ", from) ||
                        !readText("Enter Route Destination: ", to) ||
                        !readInteger("Enter positive route distance: ", 1,
                                     std::numeric_limits<int>::max(), distance)) {
                        continueRunning = false;
                        break;
                    }
                    if (graph.addRoute(from, to, distance)) {
                        std::cout << "[✓] Route added: " << from << " <-> "
                                  << to << " (" << distance << " units).\n";
                    } else {
                        std::cout << "[!] Route invalid, duplicated, or location "
                                  << "missing. Check the graph first.\n";
                    }
                } else {
                    printSection("WEIGHTED LOCATION GRAPH");
                    graph.display();
                }
                if (!continueRunning) break;
                pauseForContinue();
            }
            break;
        }
        case 4: {
            int action = 0;
            while (true) {
                printMenu("GRAPH ALGORITHMS",
                          std::vector<std::string>{"Breadth-First Search (BFS)",
                                                   "Depth-First Search (DFS)"});
                if (!readInteger("Select an option: ", 0, 2, action)) {
                    continueRunning = false;
                    break;
                }
                if (action == 0) break;
                std::string start;
                if (!readText("Enter Starting Location: ", start)) {
                    continueRunning = false;
                    break;
                }
                if (action == 1) {
                    std::cout << "BFS traversal (queue): ";
                    printTraversal(graph.breadthFirstSearch(start));
                } else {
                    std::cout << "DFS traversal (visited set): ";
                    printTraversal(graph.depthFirstSearch(start));
                }
                pauseForContinue();
            }
            break;
        }
        case 5: {
            printSection("MISSION PRIORITY QUEUE");
            std::cout << "Priority Order (max-heap; FIFO for ties):\n";
            const std::vector<std::string> ordered =
                missions.prioritizedPendingIds();
            if (ordered.empty()) {
                std::cout << "No pending missions.\n";
            }
            for (std::size_t i = 0; i < ordered.size(); ++i) {
                const Mission* mission = missions.findMission(ordered[i]);
                std::cout                 << std::right << std::setw(2) << i + 1 << ". "
                          << std::left << std::setw(12) << mission->getId()
                          << "[Priority: " << mission->getPriority() << "]\n";
            }
            if (!ordered.empty()) {
                std::cout << "Next Mission: " << ordered.front() << '\n';
            }
            pauseForContinue();
            break;
        }
        case 6:
            assignNextMission(missions, fleet, graph, assignments);
            pauseForContinue();
            break;
        case 7: {
            std::string from, to;
            if (!readText("Enter Source Location: ", from) ||
                !readText("Enter Destination: ", to)) {
                continueRunning = false;
                break;
            }
            printSection("SHORTEST ROUTE CALCULATION");
            std::cout << "Source      : " << from << '\n'
                      << "Destination : " << to << '\n'
                      << "Algorithm   : Dijkstra's Algorithm\n\n"
                      << "Calculating shortest path...\n";
            const Graph::PathResult path =
                Routing(graph).findShortestRoute(from, to);
            printPath(path);
            if (path.reachable) {
                std::cout << "[✓] Route calculation completed successfully.\n";
            }
            pauseForContinue();
            break;
        }
        case 8:
            executeMission(missions, fleet, graph, assignments);
            pauseForContinue();
            break;
        case 9:
            printSection("FLEET STATUS");
            fleet.displayFleetStatus();
            pauseForContinue();
            break;
        case 10: {
            int action = 0;
            while (true) {
                printMenu("SEARCH & SORT",
                          std::vector<std::string>{"Search Drone by ID",
                                                   "Search Mission by ID",
                                                   "Sort Drones by Battery",
                                                   "Sort Missions by Priority"});
                if (!readInteger("Select an option: ", 0, 4, action)) {
                    continueRunning = false;
                    break;
                }
                if (action == 0) break;
                if (action == 1) {
                    std::string id;
                    if (!readText("Enter Drone ID: ", id)) {
                        continueRunning = false;
                        break;
                    }
                    const Drone* drone = fleet.findDrone(id);
                    if (drone == NULL) std::cout << "[!] Drone not found.\n";
                    else printDroneRecord(*drone);
                } else if (action == 2) {
                    std::string id;
                    if (!readText("Enter Mission ID: ", id)) {
                        continueRunning = false;
                        break;
                    }
                    const Mission* mission = missions.findMission(id);
                    if (mission == NULL) std::cout << "[!] Mission not found.\n";
                    else printMissionRecord(*mission);
                } else if (action == 3) {
                    fleet.sortByBattery();
                    std::cout << "[✓] Drones sorted by battery.\n";
                    fleet.displayDrones();
                } else {
                    missions.sortByPriority();
                    std::cout << "[✓] Missions sorted by priority.\n";
                    missions.displayMissions();
                }
                if (!continueRunning) break;
                pauseForContinue();
            }
            break;
        }
        case 11:
            printSection("DEMO / TEST SCENARIOS");
            std::cout << "1. Assign M2 to see capability and battery checks.\n"
                      << "2. Execute an assigned mission and inspect fleet status.\n"
                      << "3. Add a high-battery mission to demonstrate rejection.\n"
                      << "4. Add an unsupported capability to show no-match handling.\n"
                      << "5. Add a disconnected location to test unreachable routes.\n"
                      << "Use the management menus to configure each scenario.\n";
            pauseForContinue();
            break;
        default:
            break;
        }
        if (!continueRunning) {
            std::cout << "\nInput closed. Exiting safely.\n";
            break;
        }
    }
    return 0;
}
