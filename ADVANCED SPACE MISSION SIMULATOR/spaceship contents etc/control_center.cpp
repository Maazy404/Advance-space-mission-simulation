#include "control_center.h"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

ControlCenter::ControlCenter() {}

ControlCenter::~ControlCenter() {
    for (auto mission : missions) {
        delete mission;
    }
    missions.clear();
}

void ControlCenter::addMission(Mission* mission) {
    missions.push_back(mission);
    cout << "\033[32m[INFO] Mission " << mission->getMissionID() << " added to Control Center.\033[0m\n";
}

Mission* ControlCenter::getMissionByID(const string& missionID) const {
    for (const auto& mission : missions) {
        if (mission->getMissionID() == missionID) {
            return mission;
        }
    }
    return nullptr;
}

void ControlCenter::launchMission(Mission* mission) {
    if (mission == nullptr) {
        cout << "\033[31m[ERROR] Cannot launch a null mission.\033[0m\n";
        return;
    }
    cout << "\033[32m[CONTROL CENTER] Launching mission " << mission->getMissionID() << "...\033[0m\n";
    mission->logEvent("Mission launched");
    mission->displayStatus();
}

void ControlCenter::abortMission(const string& missionID) {
    Mission* mission = getMissionByID(missionID);
    if (mission == nullptr) {
        cout << "\033[31m[ERROR] Mission with ID " << missionID << " not found.\033[0m\n";
        return;
    }
    cout << "\033[31m[CONTROL CENTER] Aborting mission " << missionID << "...\033[0m\n";
    mission->logEvent("Mission aborted");
}

void ControlCenter::evaluateAllMissions() const {
    cout << "\033[36m[CONTROL CENTER] Evaluating all missions (" << missions.size() << ") ...\033[0m\n";
    for (const auto& mission : missions) {
        mission->displayStatus();
        cout << endl;
    }
}

void ControlCenter::replayLogs(const string& missionID) const {
    Mission* mission = nullptr;
    for (const auto& m : missions) {
        if (m->getMissionID() == missionID) {
            mission = m;
            break;
        }
    }
    if (mission == nullptr) {
        cout << "\033[31m[ERROR] No mission found with ID " << missionID << "\033[0m\n";
        return;
    }
    cout << "\033[34m[CONTROL CENTER] Replaying logs for mission " << missionID << ":\033[0m\n";
    auto logs = mission->getEventHistory();
    for (const auto& logEntry : logs) {
        cout << logEntry << endl;
    }
}
