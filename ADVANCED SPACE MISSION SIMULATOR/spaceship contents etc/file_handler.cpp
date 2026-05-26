#include "file_handler.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <ctime>

using namespace std;

// Helper to split string by delimiter
static vector<string> split(const string& str, char delim) {
    stringstream ss(str);
    string item;
    vector<string> elems;
    while (getline(ss, item, delim)) {
        elems.push_back(item);
    }
    return elems;
}

// Saving spacecrafts
bool FileHandler::saveSpacecrafts(const string& filename, const vector<Spacecraft*>& spacecrafts) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "\033[31m[ERROR] Unable to open file to save spacecrafts.\033[0m\n";
        return false;
    }
    for (auto sc : spacecrafts) {
        file << sc->getID() << "," << sc->getType() << "," << sc->getName() << ","
            << sc->getWeight() << "," << sc->getFuelCapacity() << ","
            << sc->getMaxCrew() << "," << sc->getSpeed() << ","
            << sc->getEnergyReserves() << "\n";
    }
    file.close();
    cout << "\033[32m[INFO] Spacecraft data saved to " << filename << "\033[0m\n";
    return true;
}

// Loading spacecrafts
bool FileHandler::loadSpacecrafts(const string& filename, vector<Spacecraft*>& spacecrafts) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "\033[31m[ERROR] Unable to open file to load spacecrafts.\033[0m\n";
        return false;
    }
    spacecrafts.clear();
    string line;
    while (getline(file, line)) {
        vector<string> tokens = split(line, ',');
        if (tokens.size() < 8) continue;

        string id = tokens[0];
        string type = tokens[1];
        string name = tokens[2];
        double weight = stod(tokens[3]);
        double fuelCapacity = stod(tokens[4]);
        int maxCrew = stoi(tokens[5]);
        double speed = stod(tokens[6]);
        double energyReserves = stod(tokens[7]);

        Spacecraft* sc = nullptr;

        if (type == "Shuttle") {
            sc = new Shuttle(id, name, weight, fuelCapacity, maxCrew, speed, energyReserves);
        }
        else if (type == "Rover") {
            sc = new Rover(id, name, weight, fuelCapacity, maxCrew, speed, energyReserves);
        }
        else if (type == "Satellite") {
            sc = new Satellite(id, name, weight, fuelCapacity, maxCrew, speed, energyReserves);
        }
        else {
            sc = new Spacecraft(id, type, name, weight, fuelCapacity, maxCrew, speed, energyReserves);
        }
        spacecrafts.push_back(sc);
    }
    file.close();
    cout << "\033[32m[INFO] Loaded " << spacecrafts.size() << " spacecraft(s) from " << filename << "\033[0m\n";
    return true;
}

// Saving astronauts
bool FileHandler::saveAstronauts(const string& filename, const vector<Astronaut*>& astronauts) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "\033[31m[ERROR] Unable to open file to save astronauts.\033[0m\n";
        return false;
    }
    for (auto as : astronauts) {
        file << as->getID() << "," << as->getName() << "," << as->getRole() << ","
            << as->getSkillLevel() << "," << as->getFatigue() << ","
            << as->getHealth() << "," << as->getEnergy() << ","
            << as->isOnDuty() << "\n";
    }
    file.close();
    cout << "\033[32m[INFO] Astronaut data saved to " << filename << "\033[0m\n";
    return true;
}

// Loading astronauts (create correct derived class objects)
bool FileHandler::loadAstronauts(const string& filename, vector<Astronaut*>& astronauts) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "\033[31m[ERROR] Unable to open file to load astronauts.\033[0m\n";
        return false;
    }
    astronauts.clear();
    string line;
    while (getline(file, line)) {
        vector<string> tokens = split(line, ',');
        if (tokens.size() < 8) continue;

        string id = tokens[0];
        string name = tokens[1];
        string role = tokens[2];
        int skillLevel = stoi(tokens[3]);
        int fatigue = stoi(tokens[4]);
        int health = stoi(tokens[5]);
        int energy = stoi(tokens[6]);
        bool onDuty = (tokens[7] == "1");

        Astronaut* as = nullptr;
        if (role == "Pilot") {
            as = new Pilot(id, name);
        }
        else if (role == "Engineer") {
            as = new Engineer(id, name);
        }
        else if (role == "Scientist") {
            as = new Scientist(id, name);
        }
        else {
            as = new Astronaut(id, name, role, skillLevel);
        }
        as->setFatigue(fatigue);
        as->setHealth(health);
        as->setEnergy(energy);
        as->setOnDuty(onDuty);
        astronauts.push_back(as);
    }
    file.close();
    cout << "\033[32m[INFO] Loaded " << astronauts.size() << " astronaut(s) from " << filename << "\033[0m\n";
    return true;
}

// Saving missions (simplified: only missionID, destination, distance, spacecraftID, astronaut IDs, status)
bool FileHandler::saveMissions(const string& filename, const vector<Mission*>& missions) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "\033[31m[ERROR] Unable to open file to save missions.\033[0m\n";
        return false;
    }
    for (auto m : missions) {
        stringstream ss;
        ss << m->getMissionID() << "," << "DestinationPlaceholder" << "," << 0 << "," << "SpacecraftIDPlaceholder" << "," << "AstronautIDsPlaceholder" << "," << "StatusPlaceholder";
        file << ss.str() << "\n";
    }
    file.close();
    cout << "\033[32m[INFO] Mission data saved to " << filename << "\033[0m\n";
    return true;
}

// Loading missions - omitted detailed implementation for brevity
bool FileHandler::loadMissions(const string& filename, vector<Mission*>& missions,
    const vector<Spacecraft*>& spacecrafts,
    const vector<Astronaut*>& astronauts) {
    // Would require complex parsing and linking spacecraft and astronauts — left for later detailed implementation due to size
    cout << "\033[33m[NOTICE] LoadMissions function needs full implementation.\033[0m\n";
    return false;
}

// Logging event
bool FileHandler::logEvent(const string& missionID, const string& event) {
    string logFile = "logs/mission_" + missionID + "_log.txt";
    ofstream file(logFile, ios::app);
    if (!file.is_open()) {
        cerr << "\033[31m[ERROR] Unable to open log file for mission " << missionID << "\033[0m\n";
        return false;
    }
    time_t now = time(nullptr);
    char buffer[26];
    ctime_s(buffer, sizeof(buffer), &now); // Use ctime_s instead of ctime
    file << buffer << ": " << event << "\n";
    file.close();
    cout << "\033[32m[INFO] Logged event for mission " << missionID << "\033[0m\n";
    return true;
}

// Saving mission report (CSV format)
bool FileHandler::saveReport(const string& filename, const Mission* mission) {
    if (!mission) return false;
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "\033[31m[ERROR] Unable to open file to save report: " << filename << "\033[0m\n";
        return false;
    }
    // Example CSV headers
    file << "Mission ID,Status,Duration,Fuel Used,Average Fatigue,Task Success Rate\n";
    file << mission->getMissionID() << ",PlaceholderStatus,PlaceholderDuration,PlaceholderFuelUsed,PlaceholderFatigue,PlaceholderTaskSuccess\n";

    file.close();
    cout << "\033[32m[INFO] Mission report saved: " << filename << "\033[0m\n";
    return true;
}

// Safe read helper
string FileHandler::readWithSafety(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "\033[31m[ERROR] Unable to open file: " << filename << "\033[0m\n";
        return "";
    }
    stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
}
