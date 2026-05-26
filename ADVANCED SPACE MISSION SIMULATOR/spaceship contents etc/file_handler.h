#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <string>
#include <vector>
#include "spacecraft.h"
#include "astronaut.h"
#include "mission.h"
#include "environment.h"

using namespace std;

class FileHandler {
public:
    static bool saveSpacecrafts(const string& filename, const vector<Spacecraft*>& spacecrafts);
    static bool loadSpacecrafts(const string& filename, vector<Spacecraft*>& spacecrafts);

    static bool saveAstronauts(const string& filename, const vector<Astronaut*>& astronauts);
    static bool loadAstronauts(const string& filename, vector<Astronaut*>& astronauts);

    static bool saveMissions(const string& filename, const vector<Mission*>& missions);
    static bool loadMissions(const string& filename, vector<Mission*>& missions,
        const vector<Spacecraft*>& spacecrafts,
        const vector<Astronaut*>& astronauts);

    static bool logEvent(const string& missionID, const string& event);

    static bool saveReport(const string& filename, const Mission* mission);

    static string readWithSafety(const string& filename);
};

#endif // FILE_HANDLER_H
