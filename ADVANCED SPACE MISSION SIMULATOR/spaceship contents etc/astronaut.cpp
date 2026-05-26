#include "astronaut.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

Astronaut::Astronaut()
    : id(""), name("Unknown"), role("None"), skillLevel(1),
    fatigue(0), health(100), energy(100), onDuty(false) {
}

Astronaut::Astronaut(const string& id,
    const string& name,
    const string& role,
    int skillLevel)
    : id(id), name(name), role(role), skillLevel(skillLevel),
    fatigue(0), health(100), energy(100), onDuty(false) {
}

void Astronaut::performTask(const string& task) {
    if (fatigue > 80) {
        cout << "\033[33m[WARNING] " << name << " is fatigued! Task " << task << " may be incomplete.\033[0m\n";
    }
    cout << "\033[32m[INFO] " << name << " (" << role << ") performing task: " << task << "\033[0m\n";
    fatigue += 10;
    if (fatigue > 100) fatigue = 100;
    energy -= 10;
    if (energy < 0) energy = 0;
    monitorHealth();
}

void Astronaut::rest() {
    cout << "\033[34m[INFO] " << name << " resting to recover energy and health.\033[0m\n";
    fatigue -= 30;
    energy += 40;
    health += 10;

    if (fatigue < 0) fatigue = 0;
    if (energy > 100) energy = 100;
    if (health > 100) health = 100;
}

void Astronaut::updateFatigue(int amount) {
    fatigue += amount;
    if (fatigue > 100) fatigue = 100;
    if (fatigue < 0) fatigue = 0;
}

void Astronaut::monitorHealth() {
    if (fatigue > 90) {
        health -= 10;
        cout << "\033[31m[ALERT] " << name << " is highly fatigued! Health deteriorating.\033[0m\n";
    }
    if (health <= 0) {
        health = 0;
        onDuty = false;
        cout << "\033[31m[CRITICAL] " << name << " has lost health completely and is off duty!\033[0m\n";
    }
}

void Astronaut::assignTask(const string& task) {
    taskQueue.push_back(task);
    cout << "\033[34m[INFO] Task assigned to " << name << ": " << task << "\033[0m\n";
}

void Astronaut::reportStatus() const {
    cout << "=== Astronaut Status ===\n"
        << "ID: " << id << "\n"
        << "Name: " << name << " (" << role << ")\n"
        << "Skill Level: " << skillLevel << "\n"
        << "Fatigue: " << fatigue << "\n"
        << "Health: " << health << "\n"
        << "Energy: " << energy << "\n"
        << "On Duty: " << (onDuty ? "Yes" : "No") << "\n"
        << "Pending Tasks: " << (taskQueue.empty() ? "None" : "") << endl;
    for (const auto& task : taskQueue) {
        cout << "  - " << task << "\n";
    }
}

// Getters
string Astronaut::getID() const { return id; }
string Astronaut::getName() const { return name; }
string Astronaut::getRole() const { return role; }
int Astronaut::getSkillLevel() const { return skillLevel; }
int Astronaut::getFatigue() const { return fatigue; }
int Astronaut::getHealth() const { return health; }
int Astronaut::getEnergy() const { return energy; }
bool Astronaut::isOnDuty() const { return onDuty; }

// Setters
void Astronaut::setFatigue(int f) { fatigue = f; }
void Astronaut::setHealth(int h) { health = h; }
void Astronaut::setEnergy(int e) { energy = e; }
void Astronaut::setOnDuty(bool duty) { onDuty = duty; }

// Pilot implementation
Pilot::Pilot(const string& id, const string& name)
    : Astronaut(id, name, "Pilot", 5) {
}

void Pilot::performTask(const string& task) {
    cout << "\033[32m[Pilot Task] " << name << " navigating: " << task << "\033[0m\n";
    Astronaut::performTask(task);
}

void Pilot::reportStatus() const {
    cout << "--- Pilot Status ---\n";
    Astronaut::reportStatus();
}

// Engineer implementation
Engineer::Engineer(const string& id, const string& name)
    : Astronaut(id, name, "Engineer", 5) {
}

void Engineer::performTask(const string& task) {
    cout << "\033[32m[Engineer Task] " << name << " repairing: " << task << "\033[0m\n";
    Astronaut::performTask(task);
}

void Engineer::reportStatus() const {
    cout << "--- Engineer Status ---\n";
    Astronaut::reportStatus();
}

// Scientist implementation
Scientist::Scientist(const string& id, const string& name)
    : Astronaut(id, name, "Scientist", 5) {
}

void Scientist::performTask(const string& task) {
    cout << "\033[32m[Scientist Task] " << name << " researching: " << task << "\033[0m\n";
    Astronaut::performTask(task);
}

void Scientist::reportStatus() const {
    cout << "--- Scientist Status ---\n";
    Astronaut::reportStatus();
}
