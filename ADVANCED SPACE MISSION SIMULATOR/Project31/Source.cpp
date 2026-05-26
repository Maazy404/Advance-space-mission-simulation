#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <stack>
#include <iomanip>
#include <chrono>
#include <thread>
#include <random>
#include <algorithm>
#include <ctime>
#include <mutex> 
#include <cctype>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#endif

using namespace std;

// ==== Constants and ANSI color codes for CLI UI ====
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string BLUE = "\033[34m";
const string CYAN = "\033[36m";
const string MAGENTA = "\033[35m";
const string RESET = "\033[0m";
const char BEEP = '\a';

// ==== Cross-platform key input utilities without redefinition ====
bool keyPressed() {
#ifdef _WIN32
    return _kbhit() != 0;
#else
    static bool initialized = false;
    static struct termios oldt, newt;

    if (!initialized) {
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        initialized = true;
    }
    int bytesWaiting = 0;
    ioctl(STDIN_FILENO, FIONREAD, &bytesWaiting);
    return bytesWaiting > 0;
#endif
}

char getChar() {
#ifdef _WIN32
    return static_cast<char>(_getch());
#else
    char c;
    struct termios oldt, newt;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    ssize_t r = read(STDIN_FILENO, &c, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    if (r < 0) return 0;
    return c;
#endif
}

// ==== Utility Functions ====
void printColored(const string& text, const string& color) {
    cout << color << text << RESET;
}

void sleep_ms(int ms) {
    std::this_thread::sleep_for(chrono::milliseconds(ms));
}

void loadingDots(const string& msg, int repeats = 1000, int delay_ms = 50000) {
    for (int i = 0; i < repeats; ++i) {
        cout << msg;
        for (int j = 0; j < i % 4; ++j) cout << ".";
        cout << "\r";
        cout.flush();
        sleep_ms(delay_ms);
    }
    cout << string(msg.size() + 4, ' ') << "\r";
}

void loadingBar(const string& task, int length = 50, int delay_ms = 200) {
    cout << task << " [";
    for (int i = 0; i < length; ++i) cout << ' ';
    cout << "] 0%" << "\r";
    cout.flush();
    for (int i = 0; i <= length; ++i) {
        cout << task << " [";
        for (int j = 0; j < i; ++j) cout << '=';
        for (int j = i; j < length; ++j) cout << ' ';
        cout << "] " << setw(3) << (int)(100.0 * i / length) << "%\r";
        cout.flush();
        sleep_ms(delay_ms);
    }
    cout << endl;
}

void printBarGraph(const string& label, double value, double maxVal, int width = 70) {
    int filled = static_cast<int>((value / maxVal) * width);
    cout << label << ": [";
    for (int i = 0; i < filled; ++i) cout << '#';
    for (int i = filled; i < width; ++i) cout << ' ';
    cout << "] " << fixed << setprecision(1) << value << "/" << maxVal << endl;
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
#endif
}

string toLower(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

// ==== MissionClock Class ====
class MissionClock {
    chrono::steady_clock::time_point start_time;
    double speed_multiplier;

public:
    MissionClock() : speed_multiplier(1.0) {}

    void start() { start_time = chrono::steady_clock::now(); }
    void setSpeed(double speed) { speed_multiplier = speed; }

    string getElapsed() {
        auto now = chrono::steady_clock::now();
        auto elapsed_seconds = chrono::duration_cast<chrono::seconds>(now - start_time).count();
        elapsed_seconds = static_cast<long long>(elapsed_seconds * speed_multiplier);
        int hours = static_cast<int>(elapsed_seconds / 3600);
        int minutes = static_cast<int>((elapsed_seconds % 3600) / 60);
        int seconds = static_cast<int>(elapsed_seconds % 60);
        char buffer[9];
        snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d", hours, minutes, seconds);
        return string(buffer);
    }
};


// ==== Forward declarations of classes for mutual usage ====
class Spacecraft;
class Shuttle;
class Rover;
class Satellite;
class Astronaut;
class Pilot;
class Engineer;
class Scientist;
class Mission;
class Environment;
class ControlCenter;
class FileHandler;
class TaskManager;
class Logger;

// ==== Logger Class for logging events (thread safe) ====
class Logger {
    vector<string> logs;
    mutex mtx;

public:
    Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    Logger(Logger&& other) noexcept {
        lock_guard<mutex> lock(other.mtx);
        logs = std::move(other.logs);
    }

    Logger& operator=(Logger&& other) noexcept {
        if (this != &other) {
            lock_guard<mutex> lockThis(mtx);
            lock_guard<mutex> lockOther(other.mtx);
            logs = std::move(other.logs);
        }
        return *this;
    }

    void log(const string& entry) {
        lock_guard<mutex> lock(mtx);
        time_t now = time(nullptr);
        char buf[64];

#ifdef _WIN32
        struct tm timeinfo;
        localtime_s(&timeinfo, &now);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
#else
        struct tm* timeinfo = localtime(&now);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", timeinfo);
#endif
        logs.push_back(string(buf) + ": " + entry);
    }

    void dumpAll() {
        lock_guard<mutex> lock(mtx);
        for (const auto& entry : logs)
            cout << entry << endl;
    }

    void saveToFile(const string& filename) {
        lock_guard<mutex> lock(mtx);
        ofstream fout(filename, ios::app);
        if (!fout.is_open()) {
            printColored("Failed to open log file.\n", RED);
            return;
        }
        for (const auto& entry : logs)
            fout << entry << endl;
        logs.clear();
        fout.close();
    }

    void clearLogs() {
        lock_guard<mutex> lock(mtx);
        logs.clear();
    }
};

// ==== Environment Class representing planetary environment ====
class Environment {
public:
    string planetName;
    double gravity; // m/s^2
    double temperature; // Celsius
    double radiation; // arbitrary units
    double atmosphericPressure; // atm
    string terrainType;

    // Advanced attributes for environment effects
    double windSpeed; // m/s
    double dustStormSeverity; // 0-1 scale
    bool magneticStorm;

    Environment()
        : planetName("Unknown"), gravity(0), temperature(0), radiation(0), atmosphericPressure(0), terrainType("Unknown"),
        windSpeed(0), dustStormSeverity(0), magneticStorm(false) {
    }

    Environment(const string& name, double grav, double temp, double rad, double pressure, const string& terrain)
        : planetName(name), gravity(grav), temperature(temp), radiation(rad), atmosphericPressure(pressure), terrainType(terrain),
        windSpeed(0), dustStormSeverity(0), magneticStorm(false) {
    }

    void generateConditions() {
        static random_device rd;
        static mt19937 gen(rd());
        uniform_real_distribution<> dgrav(-0.05, 0.05);
        uniform_real_distribution<> dtemp(-10, 10);
        uniform_real_distribution<> drad(-0.05, 0.05);
        uniform_real_distribution<> datm(-0.2, 0.2);
        uniform_real_distribution<> wind(0, 50);
        uniform_real_distribution<> dust(0, 1);
        uniform_int_distribution<> magnetic(0, 1);

        gravity += dgrav(gen);
        temperature += dtemp(gen);
        radiation += drad(gen);
        atmosphericPressure += datm(gen);
        windSpeed = wind(gen);
        dustStormSeverity = dust(gen);
        magneticStorm = magnetic(gen) == 1;
    }

    void affectHealth(Astronaut& astro);

    void describe() {
        cout << MAGENTA << "Environment on " << planetName << ":\n";
        cout << "  Gravity: " << gravity << " m/s^2\n";
        cout << "  Temperature: " << temperature << " °C\n";
        cout << "  Radiation: " << radiation << "\n";
        cout << "  Atmospheric Pressure: " << atmosphericPressure << " atm\n";
        cout << "  Terrain: " << terrainType << "\n";
        cout << "  Wind Speed: " << windSpeed << " m/s\n";
        cout << "  Dust Storm Severity: " << dustStormSeverity << " (0-1)\n";
        cout << "  Magnetic Storm Active: " << (magneticStorm ? "Yes" : "No") << RESET << endl;
    }
};


// ==== Astronaut classes ====

class Astronaut {
protected:
    string id;
    string name;
    string role;
    int skillLevel;
    int fatigue; // 0-100
    int health;  // 0-100
    int energy;  // 0-100
    int morale;  // 0-100 new attribute
    int stressLevel; // 0-100 new attribute

    int taskLoad;
    bool onDuty;
    queue<string> taskQueue;
public:
    Astronaut(const string& _id, const string& _name, const string& _role, int skill, int fat, int hp, int en)
        : id(_id), name(_name), role(_role), skillLevel(skill), fatigue(fat), health(hp), energy(en),
        morale(75), stressLevel(0), taskLoad(0), onDuty(true) {
    }

    virtual ~Astronaut() {}
    const string& getRole() const { return role; }

    virtual void performTask() {
        if (onDuty) {
            if (!taskQueue.empty()) {
                string task = taskQueue.front();
                printColored(name + " performing task: " + task + "\n", GREEN);
                fatigue = min(100, fatigue + 10);
                energy = max(0, energy - 8);
                morale = max(0, morale - 2);
                stressLevel = min(100, stressLevel + 3);
                taskQueue.pop();
                taskLoad = max(0, taskLoad - 1);
            }
            else {
                printColored(name + " has no tasks to perform currently.\n", CYAN);
                // increase morale a bit as no pressure
                morale = min(100, morale + 5);
                stressLevel = max(0, stressLevel - 3);
            }
        }
        else {
            printColored(name + " is not on duty!\n", RED);
            cout << BEEP;
        }
    }

    void rest() {
        morale = min(100, morale + 10);
        fatigue = max(0, fatigue - 20);
        energy = min(100, energy + 25);
        stressLevel = max(0, stressLevel - 15);
        printColored(name + " is resting.\n", GREEN);
    }

    void updateFatigue(int amount) {
        fatigue = min(100, max(0, fatigue + amount));
    }

    void updateMorale(int amount) {
        morale = min(100, max(0, morale + amount));
    }

    void updateStress(int amount) {
        stressLevel = min(100, max(0, stressLevel + amount));
    }

    void monitorHealth() {
        if (fatigue > 75) {
            printColored("Warning: " + name + " is very fatigued!\n", YELLOW);
        }
        if (stressLevel > 80) {
            printColored("Warning: " + name + " is under high stress!\n", YELLOW);
        }
        if (morale < 20) {
            printColored("Warning: " + name + " has low morale!\n", YELLOW);
        }
        if (health < 30) {
            printColored("Critical: " + name + "'s health is critical!\n", RED);
            cout << BEEP;
        }
    }

    void assignTask(const string& task) {
        taskQueue.push(task);
        taskLoad++;
        printColored("Task '" + task + "' assigned to " + name + ".\n", GREEN);
    }

    void reportStatus() {
        cout << CYAN << "Astronaut: " << name << " (ID: " << id << ")\n"
            << "Role: " << role << "\nSkill Level: " << skillLevel
            << "\nFatigue: " << fatigue << "\nHealth: " << health
            << "\nEnergy: " << energy << "\nMorale: " << morale
            << "\nStress: " << stressLevel << "\nOn Duty: " << (onDuty ? "Yes" : "No")
            << "\nCurrent Task Load: " << taskLoad << "\n" << RESET << endl;
    }

    bool getOnDuty() const { return onDuty; }
    int getFatigue() const { return fatigue; }
    int getHealth() const { return health; }
    int getMorale() const { return morale; }
    int getStress() const { return stressLevel; }
    string getID() const { return id; }
    string getName() const { return name; }
    int getTaskLoad() const { return taskLoad; }

    void setOnDuty(bool duty) { onDuty = duty; }
    void setHealth(int hp) { health = max(0, min(100, hp)); }
    void adjustEnergy(int amt) { energy = max(0, min(100, energy + amt)); }

    // extended logic
    void sufferStress(int amt) {
        updateStress(amt);
        if (stressLevel >= 90) {
            health = max(0, health - 5);  // stress impacts health severely
        }
    }
};

class Pilot : public Astronaut {
public:
    Pilot(const string& id, const string& name, int skill, int fat, int hp, int en)
        : Astronaut(id, name, "Pilot", skill, fat, hp, en) {
    }

    void performTask() override {
        printColored(name + " (Pilot) is navigating spacecraft.\n", BLUE);
        Astronaut::performTask();
    }
};

class Engineer : public Astronaut {
public:
    Engineer(const string& id, const string& name, int skill, int fat, int hp, int en)
        : Astronaut(id, name, "Engineer", skill, fat, hp, en) {
    }

    void performTask() override {
        printColored(name + " (Engineer) is repairing spacecraft systems.\n", BLUE);
        Astronaut::performTask();
    }
};

class Scientist : public Astronaut {
public:
    Scientist(const string& id, const string& name, int skill, int fat, int hp, int en)
        : Astronaut(id, name, "Scientist", skill, fat, hp, en) {
    }

    void performTask() override {
        printColored(name + " (Scientist) is conducting research.\n", BLUE);
        Astronaut::performTask();
    }
};

// ==== Environment effects on Astronauts ====
void Environment::affectHealth(Astronaut& astro) {
    if (radiation > 5) {
        astro.updateFatigue(10);
        astro.sufferStress(5);
        printColored("Radiation is affecting astronaut " + astro.getName() + " (increased fatigue and stress).\n", YELLOW);
    }
    if (dustStormSeverity > 0.7) {
        astro.updateFatigue(5);
        astro.sufferStress(10);
        printColored("Severe dust storms are affecting astronaut " + astro.getName() + " (increased fatigue and stress).\n", YELLOW);
    }
    if (magneticStorm) {
        astro.sufferStress(15);
        printColored("Magnetic storms causing distress to astronaut " + astro.getName() + " (increased stress).\n", YELLOW);
    }
    if (temperature < -20 || temperature > 35) {
        astro.updateFatigue(5);
        astro.sufferStress(5);
        printColored("Extreme temperature affecting astronaut " + astro.getName() + ".\n", YELLOW);
    }
}

// ==== Spacecraft base class ====
class Spacecraft {
protected:
    string id;
    string name;
    double weight;
    double fuelCapacity;
    double fuelRemaining;
    double speed;
    double energyReserves;
    int maxCrew;
    double distanceTravelled;
    bool isOperational;

public:
    Spacecraft(const string& _id, const string& _name, double _weight, double _fuelCapacity,
        double _fuelRemaining, double _speed, double _energyReserves,
        int _maxCrew)
        : id(_id), name(_name), weight(_weight), fuelCapacity(_fuelCapacity),
        fuelRemaining(_fuelRemaining), speed(_speed),
        energyReserves(_energyReserves), maxCrew(_maxCrew),
        distanceTravelled(0), isOperational(true) {
    }

    virtual ~Spacecraft() {}

    string getID() const { return id; }
    string getName() const { return name; }
    int getMaxCrew() const { return maxCrew; }
    double getFuelRemaining() const { return fuelRemaining; }
    double getFuelCapacity() const { return fuelCapacity; }
    double getEnergyReserves() const { return energyReserves; }
    double getSpeed() const { return speed; }
    double getWeight() const { return weight; }
    double getDistanceTravelled() const { return distanceTravelled; }
    bool getIsOperational() const { return isOperational; }

    virtual void launch() {
        if (isOperational) printColored("Launching " + name + "...\n", GREEN);
        else {
            printColored("Error: " + name + " is not operational!\n", RED);
            cout << BEEP;
        }
    }

    virtual void calculateFuelUsage(double distance) {
        double usage = distance * (weight / 10000.0);
        fuelRemaining = max(0.0, fuelRemaining - usage);
    }

    virtual void updateDistance(double distance) { distanceTravelled += distance; }

    virtual void refuel(double amount) {
        fuelRemaining += amount;
        if (fuelRemaining > fuelCapacity) fuelRemaining = fuelCapacity;
    }

    virtual void consumeEnergy(double amount) {
        energyReserves = max(0.0, energyReserves - amount);
    }

    virtual void checkSystemHealth() {
        if (fuelRemaining < fuelCapacity * 0.1) printColored("Warning: Fuel below 10%\n", YELLOW);
        if (energyReserves < 20) printColored("Warning: Low energy reserves\n", YELLOW);
    }

    virtual void simulateEnvironmentImpact(const Environment& env) {
        printColored("Simulating environment impact on " + name + "...\n", BLUE);
        // Environment-based energy/fuel loss
        if (env.windSpeed > 40) {
            printColored("High wind speeds causing increased fuel consumption.\n", YELLOW);
            fuelRemaining = max(0.0, fuelRemaining - 10);
        }
    }

    virtual void simulateEvent() = 0;

    virtual void displayStatus() {
        cout << CYAN << "Spacecraft: " << name << " (ID: " << id << ")\n";
        printBarGraph("Fuel", fuelRemaining, fuelCapacity);
        printBarGraph("Energy", energyReserves, 1000);
        cout << "Distance Travelled: " << distanceTravelled << " km\n";
        cout << "Operational: " << (isOperational ? "Yes" : "No") << endl;
        cout << "Max Crew: " << maxCrew << "\n" << RESET << endl;
    }
};


class Shuttle : public Spacecraft {
public:
    Shuttle(const string& id, const string& name, double weight, double fuelCap, double fuelRem,
        double speed, double energyReserves, int maxCrew)
        : Spacecraft(id, name, weight, fuelCap, fuelRem, speed, energyReserves, maxCrew) {
    }

    void simulateEvent() override {
        static random_device rd;
        static mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 100);

        int chance = dis(gen);
        if (chance <= 5) {
            printColored("Critical Event: Fuel leak detected on Shuttle " + name + "!\n", RED);
            isOperational = false;
            cout << BEEP;
        }
        else if (chance <= 15) {
            printColored("Warning: Minor cabin pressure fluctuation on Shuttle " + name + ".\n", YELLOW);
        }
    }
};

class Rover : public Spacecraft {
public:
    Rover(const string& id, const string& name, double weight, double fuelCap, double fuelRem,
        double speed, double energyReserves, int maxCrew)
        : Spacecraft(id, name, weight, fuelCap, fuelRem, speed, energyReserves, maxCrew) {
    }

    void simulateEvent() override {
        static random_device rd;
        static mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 100);

        int chance = dis(gen);
        if (chance <= 7) {
            printColored("Critical Event: Rover " + name + " stuck on rough terrain!\n", RED);
            isOperational = false;
            cout << BEEP;
        }
        else if (chance <= 20) {
            printColored("Warning: Minor mechanical issue detected on Rover " + name + ".\n", YELLOW);
        }
    }
};

class Satellite : public Spacecraft {
public:
    Satellite(const string& id, const string& name, double weight, double fuelCap, double fuelRem,
        double speed, double energyReserves, int maxCrew)
        : Spacecraft(id, name, weight, fuelCap, fuelRem, speed, energyReserves, maxCrew) {
    }

    void simulateEvent() override {
        static random_device rd;
        static mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 100);

        int chance = dis(gen);
        if (chance <= 8) {
            printColored("Critical Event: Solar flare impacting Satellite " + name + "!\n", RED);
            isOperational = false;
            cout << BEEP;
        }
        else if (chance <= 25) {
            printColored("Warning: Communication issue detected on Satellite " + name + ".\n", YELLOW);
        }
    }
};

// ==== TaskManager for scheduling and managing astronaut tasks ====

class TaskManager {
    map<string, string> taskAssignments; // astronaut ID -> task description
    map<string, int> taskDurations;      // task description -> remaining duration (days)

public:
    TaskManager() = default;

    TaskManager(const TaskManager&) = delete;
    TaskManager& operator=(const TaskManager&) = delete;

    void assignTask(Astronaut* astro, const string& task, int duration) {
        taskAssignments[astro->getID()] = task;
        taskDurations[task] = duration;
        astro->assignTask(task);
    }

    void completeTask(Astronaut* astro) {
        auto it = taskAssignments.find(astro->getID());
        if (it != taskAssignments.end()) {
            printColored(astro->getName() + " completed task: " + it->second + "\n", GREEN);
            taskDurations.erase(it->second);
            taskAssignments.erase(it);
        }
        else {
            printColored(astro->getName() + " has no assigned task to complete.\n", YELLOW);
        }
    }

    void reassignTask(Astronaut* from, Astronaut* to) {
        auto it = taskAssignments.find(from->getID());
        if (it != taskAssignments.end()) {
            string task = it->second;
            taskAssignments.erase(it);
            taskAssignments[to->getID()] = task;
            printColored("Task '" + task + "' reassigned from " + from->getName() + " to " + to->getName() + "\n", BLUE);
        }
        else {
            printColored(from->getName() + " has no task to reassign.\n", YELLOW);
        }
    }

    bool checkOverload(Astronaut* astro) const {
        return taskAssignments.find(astro->getID()) != taskAssignments.end();
    }
};

// ==== Mission class representing space missions ====

class Mission {
public:
    string missionID;
    string destination;
    double distance;
    int durationDays;
    Spacecraft* spacecraft;
    vector<Astronaut*> crew;
    string status;
    vector<string> eventLog;
    MissionClock missionClock;
    TaskManager* taskManager;
    Logger missionLogger;

    Mission() : spacecraft(nullptr), taskManager(nullptr), distance(0.0), durationDays(0), status("Pending") {}

    Mission(const string& id, const string& dest, double dist, int dur, Spacecraft* sc, TaskManager* tm)
        : missionID(id), destination(dest), distance(dist), durationDays(dur),
        spacecraft(sc), status("Pending"), taskManager(tm) {
    }

    // Delete copy constructor and copy assignment to avoid copying
    Mission(const Mission&) = delete;
    Mission& operator=(const Mission&) = delete;

    // Define move constructor and move assignment operator
    Mission(Mission&& other) noexcept
        : missionID(std::move(other.missionID)),
        destination(std::move(other.destination)),
        distance(other.distance),
        durationDays(other.durationDays),
        spacecraft(other.spacecraft),
        crew(std::move(other.crew)),
        status(std::move(other.status)),
        eventLog(std::move(other.eventLog)),
        missionClock(std::move(other.missionClock)),
        taskManager(other.taskManager),
        missionLogger(std::move(other.missionLogger)) {
        other.spacecraft = nullptr;
        other.taskManager = nullptr;
    }

    Mission& operator=(Mission&& other) noexcept {
        if (this != &other) {
            missionID = std::move(other.missionID);
            destination = std::move(other.destination);
            distance = other.distance;
            durationDays = other.durationDays;
            spacecraft = other.spacecraft;
            crew = std::move(other.crew);
            status = std::move(other.status);
            eventLog = std::move(other.eventLog);
            missionClock = std::move(other.missionClock);
            taskManager = other.taskManager;
            missionLogger = std::move(other.missionLogger);

            other.spacecraft = nullptr;
            other.taskManager = nullptr;
        }
        return *this;
    }

    void addCrewMember(Astronaut* astro) {
        if (crew.size() < static_cast<size_t>(spacecraft->getMaxCrew())) {
            crew.push_back(astro);
            missionLogger.log("Astronaut " + astro->getName() + " added to mission.");
        }
        else {
            printColored("Crew capacity exceeded.\n", RED);
            missionLogger.log("Attempted to add astronaut " + astro->getName() + " but crew full.");
        }
    }

    void logEvent(const string& event) {
        time_t t = std::time(nullptr);
        char buf[100];
#ifdef _WIN32
        struct tm timeinfo;
        localtime_s(&timeinfo, &t);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
#else
        struct tm* timeinfo = localtime(&t);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", timeinfo);
#endif
        string logEntry = string(buf) + ": " + event;
        eventLog.push_back(logEntry);
        missionLogger.log(event);
    }

    void execute() {
        printColored("Mission " + missionID + " to " + destination + " is starting.\n", GREEN);
        status = "In Progress";
        missionLogger.log("Mission started.");
        missionClock.start();
        if (spacecraft) spacecraft->launch();

        for (int phase = 1; phase <= 3; ++phase) {
            printColored("Simulating Phase " + to_string(phase) + "...\n", BLUE);
            missionLogger.log("Phase " + to_string(phase) + " simulation started.");
            simulatePhase(phase);
            if (status == "Aborted") {
                printColored("Mission aborted.\n", RED);
                missionLogger.log("Mission aborted.");
                missionLogger.saveToFile("mission_" + missionID + "_log.txt");
                return;
            }
            missionLogger.log("Phase " + to_string(phase) + " simulation ended.");
            sleep_ms(1500);
        }

        status = "Completed";
        printColored("Mission completed successfully.\n", GREEN);
        missionLogger.log("Mission completed successfully.");
        generateReport();
        missionLogger.saveToFile("mission_" + missionID + "_log.txt");
    }

    void simulatePhase(int phase) {
        Environment env(destination, 9.8, 20, 0.5, 100, "Rocky");
        env.generateConditions();

        if (spacecraft) {
            spacecraft->simulateEnvironmentImpact(env);
            double phaseDistance = distance / 3.0;
            spacecraft->calculateFuelUsage(phaseDistance);
            spacecraft->updateDistance(phaseDistance);
            spacecraft->consumeEnergy(5 * phase);

            spacecraft->checkSystemHealth();
            if (phase == 2) spacecraft->simulateEvent();
        }

        for (auto& a : crew) {
            env.affectHealth(*a);
            a->monitorHealth();
            if (!a->getOnDuty()) a->rest();
            else a->performTask();
        }

        logEvent("Phase " + to_string(phase) + " completed.");
        printColored("Mission Time: " + missionClock.getElapsed() + "\n", BLUE);
    }


    void generateReport() {
        double avgFatigue = 0, avgMorale = 0, avgStress = 0;
        int count = static_cast<int>(crew.size());
        if (count == 0) count = 1;
        for (auto& a : crew) {
            avgFatigue += a->getFatigue();
            avgMorale += a->getMorale();
            avgStress += a->getStress();
        }
        avgFatigue /= count;
        avgMorale /= count;
        avgStress /= count;

        cout << MAGENTA << "--- Mission Report ---\n";
        cout << "Mission ID: " << missionID << "\nDestination: " << destination
            << "\nDistance: " << distance << " km\nDuration: " << durationDays << " days\n";
        cout << "Status: " << status << "\nFuel Remaining: " << (spacecraft ? spacecraft->getFuelRemaining() : 0) << "\n";
        cout << fixed << setprecision(2);
        cout << "Average Crew Fatigue: " << avgFatigue << "\n";
        cout << "Average Crew Morale: " << avgMorale << "\n";
        cout << "Average Crew Stress: " << avgStress << "\n";
        cout << "Log Summary:\n";
        for (auto& e : eventLog) cout << e << "\n";
        cout << "----------------------\n" << RESET;
    }
};

// ==== FileHandler class for persistence ====

class FileHandler {
public:
    bool saveSpacecrafts(const vector<Spacecraft*>& spacecrafts, const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            printColored("Failed to open file for saving spacecrafts.\n", RED);
            return false;
        }
        for (auto& sc : spacecrafts) {
            string t = "";
            if (dynamic_cast<Shuttle*>(sc)) t = "Shuttle";
            else if (dynamic_cast<Rover*>(sc)) t = "Rover";
            else if (dynamic_cast<Satellite*>(sc)) t = "Satellite";
            fout << sc->getID() << "," << t << "," << sc->getName() << ","
                << fixed << setprecision(2) << sc->getWeight() << "," << sc->getFuelCapacity() << ","
                << sc->getFuelRemaining() << "," << sc->getMaxCrew() << "," << sc->getSpeed() << "," << sc->getEnergyReserves() << "\n";
        }
        fout.close();
        printColored("Spacecraft data saved.\n", GREEN);
        return true;
    }

    bool loadSpacecrafts(vector<Spacecraft*>& spacecrafts, const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            printColored("Failed to open file for loading spacecrafts.\n", RED);
            return false;
        }
        spacecrafts.clear();
        string line;
        while (getline(fin, line)) {
            istringstream ss(line);
            string id, type, name;
            double weight, fuelCap, fuelRem, speed, energyReserves;
            int maxCrew;
            if (getline(ss, id, ',') && getline(ss, type, ',') && getline(ss, name, ',') &&
                (ss >> weight) && ss.get() && (ss >> fuelCap) && ss.get() && (ss >> fuelRem) && ss.get() &&
                (ss >> maxCrew) && ss.get() && (ss >> speed) && ss.get() && (ss >> energyReserves)) {
                Spacecraft* sc = nullptr;
                if (type == "Shuttle")
                    sc = new Shuttle(id, name, weight, fuelCap, fuelRem, speed, energyReserves, maxCrew);
                else if (type == "Rover")
                    sc = new Rover(id, name, weight, fuelCap, fuelRem, speed, energyReserves, maxCrew);
                else if (type == "Satellite")
                    sc = new Satellite(id, name, weight, fuelCap, fuelRem, speed, energyReserves, maxCrew);
                if (sc) spacecrafts.push_back(sc);
            }
        }
        fin.close();
        printColored("Spacecraft data loaded.\n", GREEN);
        return true;
    }

    bool saveAstronauts(const vector<Astronaut*>& astronauts, const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            printColored("Failed to open file for saving astronauts.\n", RED);
            return false;
        }
        for (auto& a : astronauts) {
            fout << a->getID() << "," << a->getName() << "," << a->getRole() << "," << a->getFatigue() << ","
                << a->getHealth() << "," << a->getMorale() << "," << a->getStress() << "\n";
        }
        fout.close();
        printColored("Astronaut data saved.\n", GREEN);
        return true;
    }

    bool loadAstronauts(vector<Astronaut*>& astronauts, const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            printColored("Failed to open file for loading astronauts.\n", RED);
            return false;
        }
        astronauts.clear();
        string line;
        while (getline(fin, line)) {
            istringstream ss(line);
            string id, name, role;
            int fatigue, health, morale, stress;
            if (getline(ss, id, ',') && getline(ss, name, ',') && getline(ss, role, ',') &&
                (ss >> fatigue) && ss.get() && (ss >> health) && ss.get() && (ss >> morale) && ss.get() && (ss >> stress)) {
                Astronaut* a = nullptr;
                if (toLower(role) == "pilot")
                    a = new Pilot(id, name, 7, fatigue, health, 100);
                else if (toLower(role) == "engineer")
                    a = new Engineer(id, name, 7, fatigue, health, 100);
                else if (toLower(role) == "scientist")
                    a = new Scientist(id, name, 7, fatigue, health, 100);
                if (a) {
                    a->updateMorale(morale - 75); // Adjust from default 75
                    a->updateStress(stress);
                    astronauts.push_back(a);
                }
            }
        }
        fin.close();
        printColored("Astronaut data loaded.\n", GREEN);
        return true;
    }

    bool savePlanets(const vector<Environment>& planets, const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            printColored("Failed to open file for saving planets.\n", RED);
            return false;
        }
        for (const auto& p : planets) {
            fout << p.planetName << "," << fixed << setprecision(2) << p.gravity << "," << p.temperature << ","
                << p.radiation << "," << p.atmosphericPressure << "," << p.terrainType << "\n";
        }
        fout.close();
        printColored("Planet data saved.\n", GREEN);
        return true;
    }

    bool loadPlanets(vector<Environment>& planets, const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            printColored("Failed to open file for loading planets.\n", RED);
            return false;
        }
        planets.clear();
        string line;
        while (getline(fin, line)) {
            istringstream ss(line);
            string name, terrain;
            double grav, temp, rad, atm;
            if (getline(ss, name, ',') && (ss >> grav) && ss.get() && (ss >> temp) && ss.get() && (ss >> rad) && ss.get() &&
                (ss >> atm) && ss.get() && getline(ss, terrain)) {
                planets.emplace_back(name, grav, temp, rad, atm, terrain);
            }
        }
        fin.close();
        printColored("Planet data loaded.\n", GREEN);
        return true;
    }

    bool saveMissions(const vector<Mission>& missions, const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            printColored("Failed to open file for saving missions.\n", RED);
            return false;
        }
        for (const auto& m : missions) {
            fout << m.missionID << "," << m.destination << "," << fixed << setprecision(2) << m.distance << ","
                << m.durationDays << "," << m.status << "," << (m.spacecraft ? m.spacecraft->getID() : "None") << ",";
            // Save crew IDs separated by semicolons
            for (size_t i = 0; i < m.crew.size(); ++i) {
                fout << m.crew[i]->getID();
                if (i != m.crew.size() - 1) fout << ";";
            }
            fout << "\n";
            // Save event log size and entries
            fout << m.eventLog.size() << "\n";
            for (const string& log : m.eventLog) {
                fout << log << "\n";
            }
        }
        fout.close();
        printColored("Mission data saved.\n", GREEN);
        return true;
    }

    bool loadMissions(vector<Mission>& missions, const vector<Spacecraft*>& spacecrafts, const vector<Astronaut*>& astronauts, const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            printColored("Failed to open file for loading missions.\n", RED);
            return false;
        }
        missions.clear();
        string line;
        while (getline(fin, line)) {
            istringstream ss(line);
            string missionID, destination, status, spacecraftID, crewIDsStr;
            double distance;
            int durationDays;
            if (getline(ss, missionID, ',') && getline(ss, destination, ',') &&
                (ss >> distance) && ss.get() && (ss >> durationDays) && ss.get() &&
                getline(ss, status, ',') && getline(ss, spacecraftID, ',') &&
                getline(ss, crewIDsStr)) {
                Spacecraft* sc = nullptr;
                for (auto& s : spacecrafts) {
                    if (s->getID() == spacecraftID) {
                        sc = s;
                        break;
                    }
                }
                Mission mission(missionID, destination, distance, durationDays, sc, nullptr);
                mission.status = status;
                istringstream crewStream(crewIDsStr);
                string crewID;
                while (getline(crewStream, crewID, ';')) {
                    for (auto& a : astronauts) {
                        if (toLower(a->getID()) == toLower(crewID)) {
                            mission.crew.push_back(a);
                            break;
                        }
                    }
                }
                // Read event log size
                size_t eventLogSize = 0;
                if (!(fin >> eventLogSize)) break;
                fin.ignore();
                for (size_t i = 0; i < eventLogSize; ++i) {
                    string logEntry;
                    if (!getline(fin, logEntry)) break;
                    mission.eventLog.push_back(logEntry);
                }
                missions.push_back(move(mission));
            }
        }
        fin.close();
        printColored("Mission data loaded.\n", GREEN);
        return true;
    }
};


// ==== ControlCenter managing the entire simulation ====

class ControlCenter {
    vector<Spacecraft*> spacecrafts;
    vector<Astronaut*> astronauts;
    vector<Environment> planets;
    vector<Mission> missions;

    TaskManager taskManager;
    FileHandler fileHandler;

    double simSpeed = 1.0;

    Logger systemLogger;  // Logs important system info

public:
    ControlCenter() {}
    ~ControlCenter() {
        for (auto sc : spacecrafts) delete sc;
        for (auto a : astronauts) delete a;
    }

    void loadInitialData() {
        //spacecrafts
        spacecrafts.push_back(new Shuttle("S1", "Enterprise", 20000, 5000, 5000, 25000, 1000, 7));
        spacecrafts.push_back(new Rover("R1", "LunarRover", 1500, 2000, 2000, 100, 200, 2));
        spacecrafts.push_back(new Satellite("O1", "Hubble", 1100, 1500, 1500, 27000, 1500, 0));
        spacecrafts.push_back(new Shuttle("S2", "Endeavour", 21000, 5100, 5000, 26000, 1100, 7));
        spacecrafts.push_back(new Rover("R2", "MarsRover", 1600, 2200, 2100, 120, 250, 2));
        spacecrafts.push_back(new Satellite("O2", "Kepler", 1200, 1600, 1500, 28000, 1600, 0));
        spacecrafts.push_back(new Shuttle("S3", "Discovery", 22000, 5200, 5000, 27000, 1200, 7));
        spacecrafts.push_back(new Rover("R3", "Curiosity", 1700, 2300, 2200, 140, 300, 2));
        spacecrafts.push_back(new Satellite("O3", "Spitzer", 1300, 1700, 1600, 29000, 1700, 0));
        spacecrafts.push_back(new Shuttle("S4", "Atlantis", 23000, 5300, 5000, 28000, 1300, 7));
        spacecrafts.push_back(new Rover("R4", "Perseverance", 1800, 2400, 2300, 160, 350, 2));
        spacecrafts.push_back(new Satellite("O4", "Hubble2", 1400, 1800, 1700, 30000, 1800, 0));
        spacecrafts.push_back(new Shuttle("S5", "Columbia", 24000, 5400, 5000, 29000, 1400, 7));
        spacecrafts.push_back(new Rover("R5", "Spirit", 1900, 2500, 2400, 180, 400, 2));
        spacecrafts.push_back(new Satellite("O5", "Chandra", 1500, 1900, 1800, 31000, 1900, 0));
        spacecrafts.push_back(new Shuttle("S6", "Challenger", 25000, 5500, 5000, 30000, 1500, 7));
        spacecrafts.push_back(new Rover("R6", "Opportunity", 2000, 2600, 2500, 200, 450, 2));
        spacecrafts.push_back(new Satellite("O6", "Voyager", 1600, 2000, 1900, 32000, 2000, 0));
        spacecrafts.push_back(new Shuttle("S7", "Endeavour2", 26000, 5600, 5000, 31000, 1600, 7));
        spacecrafts.push_back(new Rover("R7", "Curiosity2", 2100, 2700, 2600, 220, 500, 2));
        spacecrafts.push_back(new Satellite("O7", "Kepler2", 1700, 2100, 2000, 33000, 2100, 0));
        spacecrafts.push_back(new Shuttle("S8", "Discovery2", 27000, 5700, 5000, 32000, 1700, 7));
        spacecrafts.push_back(new Rover("R8", "Perseverance2", 2200, 2800, 2700, 240, 550, 2));
        spacecrafts.push_back(new Satellite("O8", "Spitzer2", 1800, 2200, 2100, 34000, 2200, 0));

        //astronauts
        astronauts.push_back(new Pilot("A1", "John Doe", 8, 10, 100, 100));
        astronauts.push_back(new Engineer("A2", "Alice Smith", 7, 20, 90, 95));
        astronauts.push_back(new Scientist("A3", "Bob Johnson", 9, 15, 85, 80));
        astronauts.push_back(new Engineer("A4", "Ayesha Khan", 7, 18, 95, 90));      // Muslim
        astronauts.push_back(new Scientist("A5", "Raj Patel", 6, 14, 88, 85));       // Hindu
        astronauts.push_back(new Pilot("A6", "Harjeet Singh", 8, 16, 92, 88));       // Sikh
        astronauts.push_back(new Engineer("A7", "David Cohen", 9, 12, 89, 91));      // Jewish
        astronauts.push_back(new Scientist("A8", "Michael Smith", 7, 20, 90, 87));   // Christian
        astronauts.push_back(new Pilot("A9", "Li Wei", 8, 11, 93, 89));              // Chinese
        astronauts.push_back(new Engineer("A10", "Fatima Zahra", 7, 13, 87, 86));    // Muslim
        astronauts.push_back(new Scientist("A11", "Priya Sharma", 9, 15, 91, 88));   // Hindu
        astronauts.push_back(new Pilot("A12", "Amrit Kaur", 6, 18, 89, 90));         // Sikh
        astronauts.push_back(new Engineer("A13", "Rachel Levi", 7, 14, 92, 85));     // Jewish
        astronauts.push_back(new Scientist("A14", "Emily Johnson", 8, 12, 90, 83));  // Christian
        astronauts.push_back(new Pilot("A15", "Zhang Min", 9, 10, 96, 87));          // Chinese
        astronauts.push_back(new Engineer("A16", "Omar Farooq", 7, 15, 85, 88));     // Muslim
        astronauts.push_back(new Scientist("A17", "Anjali Desai", 8, 11, 94, 89));   // Hindu
        astronauts.push_back(new Pilot("A18", "Gurpreet Singh", 6, 17, 88, 84));     // Sikh
        astronauts.push_back(new Engineer("A19", "Moses Goldstein", 9, 13, 90, 86)); // Jewish
        astronauts.push_back(new Scientist("A20", "John Carter", 7, 16, 91, 85));    // Christian
        astronauts.push_back(new Pilot("A21", "Chen Yu", 8, 14, 92, 88));            // Chinese
        astronauts.push_back(new Engineer("A22", "Zainab Ali", 7, 19, 89, 87));      // Muslim
        astronauts.push_back(new Scientist("A23", "Kiran Kumar", 8, 10, 90, 86));    // Hindu
        astronauts.push_back(new Pilot("A24", "Simran Kaur", 6, 18, 93, 84));        // Sikh
        astronauts.push_back(new Engineer("A25", "Leah Abram", 9, 12, 88, 90));      // Jewish
        astronauts.push_back(new Scientist("A26", "Grace Miller", 7, 14, 87, 85));   // Christian
        astronauts.push_back(new Pilot("A27", "Huang Lei", 8, 13, 95, 89));          // Chinese
        astronauts.push_back(new Engineer("A28", "Yusuf Ahmed", 6, 17, 84, 83));     // Muslim
        astronauts.push_back(new Scientist("A29", "Ravi Mehra", 9, 16, 93, 92));     // Hindu
        astronauts.push_back(new Pilot("A30", "Jagdeep Kaur", 7, 11, 89, 88));       // Sikh
        astronauts.push_back(new Engineer("A31", "Isaac Rosen", 8, 10, 90, 87));     // Jewish
        astronauts.push_back(new Scientist("A32", "Linda Baker", 7, 15, 91, 84));    // Christian
        astronauts.push_back(new Pilot("A33", "Wang Jie", 9, 12, 94, 86));           // Chinese
        astronauts.push_back(new Engineer("A34", "Bilal Qureshi", 6, 14, 87, 85));   // Muslim
        astronauts.push_back(new Scientist("A35", "Sneha Reddy", 7, 19, 88, 90));    // Hindu
        astronauts.push_back(new Pilot("A36", "Rajveer Singh", 8, 13, 86, 87));      // Sikh
        astronauts.push_back(new Engineer("A37", "Esther Blum", 9, 11, 93, 91));     // Jewish
        astronauts.push_back(new Scientist("A38", "Mark Thompson", 6, 18, 85, 84));  // Christian
        astronauts.push_back(new Pilot("A39", "Liu Yang", 7, 15, 90, 88));           // Chinese
        astronauts.push_back(new Engineer("A40", "Noor Jahan", 8, 16, 94, 86));      // Muslim
        astronauts.push_back(new Scientist("A41", "Arjun Rao", 9, 12, 90, 92));      // Hindu
        astronauts.push_back(new Pilot("A42", "Baldev Singh", 7, 17, 91, 89));       // Sikh
        astronauts.push_back(new Engineer("A43", "Nathan Greenberg", 8, 14, 89, 85));// Jewish
        astronauts.push_back(new Scientist("A44", "Paul Anderson", 6, 19, 88, 87));  // Christian
        astronauts.push_back(new Pilot("A45", "Zhao Fang", 9, 10, 92, 90));          // Chinese
        astronauts.push_back(new Engineer("A46", "Imran Khalid", 6, 18, 85, 84));    // Muslim
        astronauts.push_back(new Scientist("A47", "Lakshmi Menon", 8, 14, 91, 89));  // Hindu
        astronauts.push_back(new Pilot("A48", "Kamaljit Kaur", 7, 16, 93, 86));      // Sikh
        astronauts.push_back(new Engineer("A49", "Reuben Weiss", 9, 12, 90, 88));    // Jewish
        astronauts.push_back(new Scientist("A50", "Peter Adams", 6, 20, 92, 87));    // Christian
        astronauts.push_back(new Pilot("A51", "Xiao Ming", 7, 15, 88, 84));          // Chinese
        astronauts.push_back(new Engineer("A52", "Sarah Iqbal", 8, 11, 86, 89));     // Muslim
        astronauts.push_back(new Scientist("A53", "Manoj Verma", 9, 13, 94, 85));    // Hindu
        astronauts.push_back(new Pilot("A54", "Tejinder Singh", 7, 18, 91, 83));     // Sikh
        astronauts.push_back(new Engineer("A55", "Naomi Katz", 6, 19, 93, 86));      // Jewish
        astronauts.push_back(new Scientist("A56", "Jennifer Clark", 8, 12, 89, 88)); // Christian
        astronauts.push_back(new Pilot("A57", "Sun Zhi", 9, 10, 95, 90));            // Chinese
        astronauts.push_back(new Engineer("A58", "Faisal Rehman", 7, 14, 90, 87));   // Muslim
        astronauts.push_back(new Scientist("A59", "Vikas Bhatt", 6, 16, 88, 84));    // Hindu
        astronauts.push_back(new Pilot("A60", "Navneet Kaur", 8, 12, 92, 86));       // Sikh
        astronauts.push_back(new Engineer("A61", "Aaron Rubin", 9, 13, 91, 89));     // Jewish
        astronauts.push_back(new Scientist("A62", "Robert Evans", 7, 18, 90, 83));   // Christian
        astronauts.push_back(new Pilot("A63", "Qin Li", 8, 14, 87, 88));             // Chinese
        astronauts.push_back(new Engineer("A64", "Hina Shaikh", 6, 17, 94, 85));     // Muslim
        astronauts.push_back(new Scientist("A65", "Sanjay Gupta", 9, 10, 91, 92));   // Hindu
        astronauts.push_back(new Pilot("A66", "Surjeet Singh", 7, 19, 89, 84));      // Sikh
        astronauts.push_back(new Engineer("A67", "Benjamin Adler", 8, 12, 90, 86));  // Jewish
        astronauts.push_back(new Scientist("A68", "Sarah White", 7, 16, 93, 87));    // Christian
        astronauts.push_back(new Pilot("A69", "Tang Bo", 9, 11, 92, 89));            // Chinese
        astronauts.push_back(new Engineer("A70", "Nadia Mirza", 6, 13, 88, 83));     // Muslim
        astronauts.push_back(new Scientist("A71", "Ashok Iyer", 8, 15, 89, 90));     // Hindu
        astronauts.push_back(new Pilot("A72", "Parminder Singh", 9, 17, 91, 85));    // Sikh
        astronauts.push_back(new Engineer("A73", "Shlomo Yitzhak", 7, 19, 92, 87));  // Jewish
        astronauts.push_back(new Scientist("A74", "Andrew Scott", 6, 14, 90, 84));   // Christian
        astronauts.push_back(new Pilot("A75", "Lin Mei", 8, 10, 94, 88));            // Chinese
        astronauts.push_back(new Engineer("A76", "Suleman Nasir", 7, 18, 93, 86));   // Muslim
        astronauts.push_back(new Scientist("A77", "Ritika Joshi", 9, 13, 87, 85));   // Hindu
        astronauts.push_back(new Pilot("A78", "Taranjit Singh", 6, 16, 90, 89));     // Sikh

        //planets
        planets.push_back(Environment("Mars", 3.71, -60, 0.3, 0.006, "Rocky"));
        planets.push_back(Environment("Iploist", 9.81, 15, 0.0001, 1.0, "Varied"));
        planets.push_back(Environment("Venus", 8.87, 462, 0.8, 92.0, "Rocky"));
        planets.push_back(Environment("Mercury", 3.7, 167, 0.5, 0.00001, "Rocky"));
        planets.push_back(Environment("Jupiter", 24.79, -145, 2.0, 0.2, "Gas Giant"));
        planets.push_back(Environment("Saturn", 10.44, -178, 1.8, 0.1, "Gas Giant"));
        planets.push_back(Environment("Uranus", 8.69, -224, 1.5, 0.05, "Ice Giant"));
        planets.push_back(Environment("Neptune", 11.15, -218, 1.6, 0.06, "Ice Giant"));
        planets.push_back(Environment("Pluto", 0.62, -229, 0.1, 0.000001, "Icy Dwarf"));
        planets.push_back(Environment("Kepler-22b", 10.5, 22, 0.9, 0.95, "Oceanic"));
        planets.push_back(Environment("Proxima b", 11.1, -39, 0.7, 0.4, "Rocky"));
        planets.push_back(Environment("TRAPPIST-1d", 8.3, 19, 0.6, 0.7, "Rocky"));
        planets.push_back(Environment("TRAPPIST-1e", 9.1, 15, 0.5, 0.8, "Rocky"));
        planets.push_back(Environment("TRAPPIST-1f", 7.5, -5, 0.7, 0.6, "Ice-Rocky"));
        planets.push_back(Environment("TRAPPIST-1g", 6.9, -30, 0.8, 0.3, "Icy"));
        planets.push_back(Environment("Kepler-452b", 9.8, 18, 0.6, 0.95, "Rocky"));
        planets.push_back(Environment("Gliese 581g", 10.2, 12, 0.4, 0.9, "Rocky"));
        planets.push_back(Environment("HD 40307g", 11.3, 5, 0.5, 0.85, "Rocky"));
        planets.push_back(Environment("Wolf 1061c", 7.6, -10, 0.4, 0.8, "Rocky"));
        planets.push_back(Environment("Ross 128b", 9.7, 20, 0.3, 0.95, "Rocky"));
        planets.push_back(Environment("GJ 1214b", 8.1, 120, 0.9, 1.5, "Oceanic"));
        planets.push_back(Environment("55 Cancri e", 20.0, 2400, 3.0, 1.9, "Volcanic"));
        planets.push_back(Environment("CoRoT-7b", 22.4, 2500, 2.5, 1.3, "Volcanic"));
        planets.push_back(Environment("TOI 700 d", 9.6, 22, 0.4, 0.97, "Rocky"));
        planets.push_back(Environment("Kapteyn b", 10.8, -50, 0.2, 0.7, "Rocky"));
        planets.push_back(Environment("Tau Ceti f", 10.0, 0, 0.5, 0.9, "Rocky"));
        planets.push_back(Environment("LHS 1140 b", 11.0, 10, 0.6, 0.85, "Rocky"));
        planets.push_back(Environment("K2-18b", 9.0, -40, 0.3, 1.0, "Mini-Neptune"));
        planets.push_back(Environment("PSO J318.5-22", 8.0, -100, 0.1, 0.2, "Gas Giant"));
        planets.push_back(Environment("Eris", 0.82, -231, 0.1, 0.000001, "Icy Dwarf"));
        planets.push_back(Environment("Haumea", 0.44, -240, 0.1, 0.000001, "Icy Dwarf"));
        planets.push_back(Environment("Makemake", 0.5, -243, 0.05, 0.000001, "Icy Dwarf"));
        planets.push_back(Environment("Ceres", 0.27, -105, 0.05, 0.0001, "Rocky"));
        planets.push_back(Environment("Titan", 1.35, -179, 0.6, 1.5, "Icy"));
        planets.push_back(Environment("Europa", 1.31, -160, 0.4, 0.0005, "Icy"));
        planets.push_back(Environment("Ganymede", 1.43, -113, 0.3, 0.0008, "Icy"));
        planets.push_back(Environment("Callisto", 1.24, -139, 0.2, 0.0007, "Icy"));
        planets.push_back(Environment("Io", 1.8, -143, 2.0, 0.00001, "Volcanic"));
        planets.push_back(Environment("Enceladus", 0.11, -201, 0.3, 0.0002, "Icy"));
        planets.push_back(Environment("Oberon", 0.35, -203, 0.1, 0.00005, "Icy"));
        planets.push_back(Environment("Triton", 0.78, -235, 0.2, 0.0004, "Icy"));
        planets.push_back(Environment("Rhea", 0.26, -174, 0.15, 0.00006, "Icy"));
        planets.push_back(Environment("Charon", 0.29, -220, 0.1, 0.00002, "Icy"));
        planets.push_back(Environment("Planet X", 6.0, -150, 0.5, 0.01, "Hypothetical"));
        planets.push_back(Environment("Vulcan", 8.2, 450, 0.9, 0.5, "Rocky"));
        planets.push_back(Environment("Pandora", 9.5, 30, 0.6, 0.8, "Jungle"));
        planets.push_back(Environment("LV-426", 7.7, -10, 1.2, 0.9, "Volcanic"));
        planets.push_back(Environment("Namek", 9.8, 25, 0.5, 1.1, "Oceanic"));

        systemLogger.log("Initial data loaded.");
    }

    void showMainMenu() {
        bool running = true;
        while (running) {
            clearScreen();
            cout << BLUE << "--- Advanced Space Simulator Main Menu ---" << RESET << "\n"
                << "1. View Spacecrafts\n"
                << "2. View Astronauts\n"
                << "3. View Planets\n"
                << "4. Run Mission\n"
                << "5. Review Mission Logs\n"
                << "6. Adjust Simulation Speed (" << fixed << setprecision(1) << simSpeed << "x)\n"
                << "7. Save Data\n"
                << "8. Load Data\n"
                << "9. Exit\n"
                << "Select option (1-9): ";

            int choice = 0;
            cin >> choice; cin.ignore();
            systemLogger.log("Menu choice selected: " + to_string(choice));

            switch (choice) {
            case 1: viewSpacecrafts(); break;
            case 2: viewAstronauts(); break;
            case 3: viewPlanets(); break;
            case 4: runMission(); break;
            case 5: reviewMissionLogs(); break;
            case 6: adjustSimSpeed(); break;
            case 7: saveAllData(); break;
            case 8: loadAllData(); break;
            case 9: running = false; break;
            default:
                printColored("Invalid input. Press ENTER to try again.\n", RED);
                cin.get();
            }
        }
        printColored("Exiting simulation. Goodbye!\n", GREEN);
        systemLogger.saveToFile("system_log.txt");
    }

    void viewSpacecrafts() {
        clearScreen();
        printColored("---- Spacecraft Status ----\n", CYAN);
        if (spacecrafts.empty()) {
            printColored("No spacecrafts loaded.\n", YELLOW);
        }
        else {
            for (auto sc : spacecrafts)
                sc->displayStatus();
        }
        cout << "Press ENTER to return to menu...";
        cin.get();
    }

    void viewAstronauts() {
        clearScreen();
        printColored("---- Astronaut Status ----\n", CYAN);
        if (astronauts.empty()) {
            printColored("No astronauts loaded.\n", YELLOW);
        }
        else {
            for (auto a : astronauts)
                a->reportStatus();
        }
        cout << "Press ENTER to return to menu...";
        cin.get();
    }

    void viewPlanets() {
        clearScreen();
        printColored("---- Planets ----\n", CYAN);
        if (planets.empty()) {
            printColored("No planetary data loaded.\n", YELLOW);
        }
        else {
            for (auto& p : planets)
                p.describe();
        }
        cout << "Press ENTER to return to menu...";
        cin.get();
    }

    void runMission() {
        clearScreen();
        if (spacecrafts.empty() || astronauts.empty()) {
            printColored("No spacecrafts or astronauts available.\n", RED);
            cout << "Press ENTER to return to menu...";
            cin.get();
            return;
        }

        cout << "Available Spacecrafts:\n";
        for (auto& sc : spacecrafts)
            cout << sc->getID() << " - " << sc->getName() << "\n";

        cout << "Select spacecraft ID: ";
        string scID; getline(cin, scID);

        Spacecraft* selectedSC = nullptr;
        for (auto& sc : spacecrafts) {
            if (sc->getID() == scID) {
                selectedSC = sc;
                break;
            }
        }
        if (!selectedSC) {
            printColored("Invalid spacecraft ID.\n", RED);
            cout << "Press ENTER to return to menu...";
            cin.get();
            return;
        }

        cout << "Available Astronauts:\n";
        for (auto& a : astronauts) {
            cout << a->getID() << " - " << a->getName() << " (" << a->getRole() << ")\n";
        }

        cout << "Enter crew IDs separated by spaces (max " << selectedSC->getMaxCrew() << "), then ENTER:\n";
        string line; getline(cin, line);
        istringstream iss(line);
        vector<Astronaut*> crew;
        string id;
        while (iss >> id) {
            for (auto& a : astronauts) {
                if (toLower(a->getID()) == toLower(id)) {
                    crew.push_back(a);
                    break;
                }
            }
        }

        if (crew.size() > static_cast<size_t>(selectedSC->getMaxCrew())) {
            printColored("Crew exceeds max capacity.\n", RED);
            cout << "Press ENTER to return to menu...";
            cin.get();
            return;
        }

        cout << "Enter mission destination (planet name): ";
        string dest; getline(cin, dest);

        bool foundPlanet = false;
        Environment missionEnv("Unknown", 9.81, 15, 0.0, 1.0, "Unknown");
        for (auto& p : planets) {
            if (toLower(p.planetName) == toLower(dest)) {
                missionEnv = p;
                foundPlanet = true;
                break;
            }
        }

        if (!foundPlanet) {
            printColored("Planet not found; using default environment.\n", YELLOW);
        }

        cout << "Enter mission distance in kilometers: ";
        double dist = 0;
        cin >> dist;
        cin.ignore();

        cout << "Enter mission duration in days: ";
        int dur = 0;
        cin >> dur;
        cin.ignore();

        string missionID = "M" + to_string(missions.size() + 1);
        Mission mission(missionID, dest, dist, dur, selectedSC, &taskManager);
        for (auto& c : crew)
            mission.addCrewMember(c);

        missions.push_back(move(mission));

        missions.back().execute();

        cout << "Press ENTER to continue...";
        cin.get();
    }

    void reviewMissionLogs() {
        clearScreen();
        if (missions.empty()) {
            printColored("No missions have been executed yet.\n", YELLOW);
            cout << "Press ENTER to return to menu...";
            cin.get();
            return;
        }
        cout << "Completed Missions:\n";
        for (size_t i = 0; i < missions.size(); ++i) {
            cout << i + 1 << ". " << missions[i].missionID << " to " << missions[i].destination
                << " (" << missions[i].status << ")\n";
        }
        cout << "Select mission log number to view, or 0 to return: ";
        int choice;
        cin >> choice;
        cin.ignore();
        if (choice <= 0 || choice > (int)missions.size()) return;

        clearScreen();
        cout << "--- Mission Log for " << missions[choice - 1].missionID << " ---\n";
        for (auto& e : missions[choice - 1].eventLog)
            cout << e << "\n";
        cout << "----------------------------\n";
        cout << "Press ENTER to return...";
        cin.get();
    }

    void adjustSimSpeed() {
        cout << "Enter simulation speed multiplier (1 - 10): ";
        int spd; cin >> spd; cin.ignore();
        simSpeed = max(1, min(spd, 10));
        printColored("Simulation speed set to " + to_string(static_cast<int>(simSpeed)) + "x.\n", GREEN);
        cout << "Press ENTER to continue...";
        cin.get();
    }

    void saveAllData() {
        printColored("Saving spacecraft data...\n", CYAN);
        fileHandler.saveSpacecrafts(spacecrafts, "spacecraft_data.csv");
        printColored("Saving astronaut data...\n", CYAN);
        fileHandler.saveAstronauts(astronauts, "astronaut_data.csv");
        printColored("Saving planet data...\n", CYAN);
        fileHandler.savePlanets(planets, "planet_data.csv");
        printColored("Saving mission data...\n", CYAN);
        fileHandler.saveMissions(missions, "mission_data.csv");

        systemLogger.log("Data saved.");
        cout << "Press ENTER to continue...";
        cin.get();
    }

    void loadAllData() {
        printColored("Loading spacecraft data...\n", CYAN);
        if (!fileHandler.loadSpacecrafts(spacecrafts, "spacecraft_data.csv")) {
            printColored("Failed to load spacecrafts.\n", RED);
        }
        printColored("Loading astronaut data...\n", CYAN);
        if (!fileHandler.loadAstronauts(astronauts, "astronaut_data.csv")) {
            printColored("Failed to load astronauts.\n", RED);
        }
        printColored("Loading planet data...\n", CYAN);
        if (!fileHandler.loadPlanets(planets, "planet_data.csv")) {
            printColored("Failed to load planets.\n", RED);
        }
        printColored("Loading mission data...\n", CYAN);
        if (!fileHandler.loadMissions(missions, spacecrafts, astronauts, "mission_data.csv")) {
            printColored("Failed to load missions.\n", RED);
        }

        systemLogger.log("Data loaded.");
        cout << "Press ENTER to continue...";
        cin.get();
    }
};


// ==== Main function ====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ControlCenter controlCenter;
    controlCenter.loadInitialData();

    printColored("Welcome to Advanced Space Simulator\n", BLUE);
    loadingDots("Initializing", 8, 300);
    loadingBar("Loading Data", 30, 70);

    controlCenter.showMainMenu();

    printColored("Thank you for using Advanced Space Simulator! Goodbye!\n", GREEN);
    return 0;
}

