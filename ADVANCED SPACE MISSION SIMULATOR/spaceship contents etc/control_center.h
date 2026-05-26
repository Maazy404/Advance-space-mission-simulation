#ifndef CONTROL_CENTER_H
#define CONTROL_CENTER_H

#include <string>
#include <vector>
#include "mission.h"
#include "spacecraft.h"
#include "astronaut.h"
#include "environment.h"

using namespace std;

class ControlCenter {
private:
    vector<Mission*> missions;

public:
    ControlCenter();
    ~ControlCenter();

    void launchMission(Mission* mission);
    void abortMission(const string& missionID);
    void evaluateAllMissions() const;
    void replayLogs(const string& missionID) const;

    void addMission(Mission* mission);
    Mission* getMissionByID(const string& missionID) const;
};

#endif // CONTROL_CENTER_H
