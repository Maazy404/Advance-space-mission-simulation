#ifndef MISSION_H
#define MISSION_H

#include <vector>
#include <string>
#include "spacecraft.h"
#include "astronaut.h"

using namespace std;

class Mission {
private:
    string missionID;
    string destination;
    double distance;
    double duration; // in hours
    vector<Astronaut*> crew;
    Spacecraft* spacecraft;
    string status;
    vector<string> eventHistory;
    double elapsedTime; // track elapsed mission time (seconds)

public:
    Mission(const string& id,
        const string& destination,
        double distance,
        Spacecraft* spacecraft,
        const vector<Astronaut*>& crew);

    void executeMission();
    double calculateDuration();
    void simulatePhase();
    void checkResourceLevels();
    void logEvent(const string& event);
    void handleEmergency(const string& emergency);
    void displayStatus() const;
    void addCrewMember(Astronaut* astronaut);
    void removeCrewMember(const string& astronautID);
    bool isMissionComplete() const;
    string getMissionID() const;
    vector<string> getEventHistory() const;
};

#endif 
