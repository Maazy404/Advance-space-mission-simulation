#include "spacecraft.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

Spacecraft::Spacecraft()
    : id(""), type("Generic"), name("Unnamed"), weight(0), fuelCapacity(0),
    fuelRemaining(0), speed(0), energyReserves(100), maxCrew(0),
    distanceTravelled(0), isOperational(true) {
}

Spacecraft::Spacecraft(const string& id,
    const string& type,
    const string& name,
    double weight,
    double fuelCapacity,
    int maxCrew,
    double speed,
    double energyReserves)
    : id(id), type(type), name(name), weight(weight), fuelCapacity(fuelCapacity),
    fuelRemaining(fuelCapacity), speed(speed), energyReserves(energyReserves),
    maxCrew(maxCrew), distanceTravelled(0), isOperational(true) {
}

void Spacecraft::launch() {
    if (isOperational) {
        if (fuelRemaining <= 0) {
            cout << "\033[31m[ERROR] Fuel insufficient to launch!\033[0m\n";
            return;
        }
        cout << "\033[32m[INFO] Spacecraft " << name << " launching!\033[0m\n";
        fuelRemaining -= calculateFuelUsage(10); // launching consumes fuel
        consumeEnergy(5);
    }
    else {
        cout << "\033[31m[ERROR] Spacecraft " << name << " is not operational!\033[0m\n";
    }
}

double Spacecraft::calculateFuelUsage(double distance) {
    // basic fuel usage: proportional to weight and distance
    double fuelUsed = (weight / 1000.0) * distance * 0.8;
    return (fuelUsed > fuelRemaining) ? fuelRemaining : fuelUsed;
}

void Spacecraft::updateDistance(double distance) {
    distanceTravelled += distance;
    cout << "\033[34m[INFO] " << name << " travelled " << fixed << setprecision(2) << distance
        << " units. Total distance: " << distanceTravelled << "\033[0m\n";
}

void Spacecraft::refuel(double amount) {
    fuelRemaining += amount;
    if (fuelRemaining > fuelCapacity)
        fuelRemaining = fuelCapacity;
    cout << "\033[32m[INFO] Refueled " << name << " by " << amount << ". Fuel now: " << fuelRemaining << "\033[0m\n";
}

void Spacecraft::consumeEnergy(double amount) {
    energyReserves -= amount;
    if (energyReserves < 0)
        energyReserves = 0;
    cout << "\033[34m[INFO] Energy consumed by " << name << ": " << amount
        << ". Remaining: " << energyReserves << "\033[0m\n";
}

bool Spacecraft::checkSystemHealth() {
    if (fuelRemaining <= 0 || energyReserves <= 0) {
        isOperational = false;
    }
    return isOperational;
}

void Spacecraft::simulateEnvironmentImpact(double gravity, double radiation) {
    // Basic impact: gravity affects energy, radiation affects operational status randomly
    energyReserves -= gravity * 0.05;
    int radImpact = rand() % 100;
    if (radImpact < static_cast<int>(radiation)) {
        isOperational = false;
        cout << "\033[31m[WARNING] Radiation has damaged " << name << "! Systems failing.\033[0m\n";
    }
    if (energyReserves < 0)
        energyReserves = 0;
}

void Spacecraft::simulateEvent() {
    // Base: random event simulation
    int eventChance = rand() % 100;
    if (eventChance < 10) {
        cout << "\033[33m[EVENT] Minor system glitch on " << name << ".\033[0m\n";
        energyReserves -= 5;
    }
    else {
        cout << "\033[34m[EVENT] No significant events occurred on " << name << ".\033[0m\n";
    }
}

string Spacecraft::getID() const {
    return id;
}
string Spacecraft::getType() const {
    return type;
}
string Spacecraft::getName() const {
    return name;
}
double Spacecraft::getWeight() const {
    return weight;
}
double Spacecraft::getFuelCapacity() const {
    return fuelCapacity;
}
double Spacecraft::getFuelRemaining() const {
    return fuelRemaining;
}
double Spacecraft::getSpeed() const {
    return speed;
}
double Spacecraft::getEnergyReserves() const {
    return energyReserves;
}
int Spacecraft::getMaxCrew() const {
    return maxCrew;
}
double Spacecraft::getDistanceTravelled() const {
    return distanceTravelled;
}
bool Spacecraft::getIsOperational() const {
    return isOperational;
}

void Spacecraft::setFuelRemaining(double fuel) {
    fuelRemaining = fuel;
}
void Spacecraft::setEnergyReserves(double energy) {
    energyReserves = energy;
}
void Spacecraft::setIsOperational(bool state) {
    isOperational = state;
}

void Spacecraft::displayStatus() const {
    cout << "=== Spacecraft Status ===\n"
        << "ID: " << id << "\n"
        << "Name: " << name << " (" << type << ")\n"
        << "Weight: " << weight << " tons\n"
        << "Speed: " << speed << " km/s\n"
        << "Fuel: " << fuelRemaining << "/" << fuelCapacity << "\n"
        << "Energy Reserves: " << energyReserves << "\n"
        << "Max Crew: " << maxCrew << "\n"
        << "Distance Travelled: " << distanceTravelled << "\n"
        << "Operational: " << (isOperational ? "Yes" : "No") << endl;
}

// Shuttle derived class
Shuttle::Shuttle(const string& id,
    const string& name,
    double weight,
    double fuelCapacity,
    int maxCrew,
    double speed,
    double energyReserves)
    : Spacecraft(id, "Shuttle", name, weight, fuelCapacity, maxCrew, speed, energyReserves) {
}

void Shuttle::simulateEvent() {
    int eventChance = rand() % 100;
    if (eventChance < 15) {
        cout << "\033[33m[EVENT] Shuttle " << name << " experienced engine instability.\033[0m\n";
        energyReserves -= 10;
        fuelRemaining -= 5;
        if (energyReserves < 0) energyReserves = 0;
        if (fuelRemaining < 0) fuelRemaining = 0;
    }
    else {
        cout << "\033[34m[EVENT] Shuttle " << name << " is operating within normal parameters.\033[0m\n";
    }
}

void Shuttle::displayStatus() const {
    cout << "--- Shuttle Status ---\n";
    Spacecraft::displayStatus();
}

// Rover derived class
Rover::Rover(const string& id,
    const string& name,
    double weight,
    double fuelCapacity,
    int maxCrew,
    double speed,
    double energyReserves)
    : Spacecraft(id, "Rover", name, weight, fuelCapacity, maxCrew, speed, energyReserves) {
}

void Rover::simulateEvent() {
    int eventChance = rand() % 100;
    if (eventChance < 20) {
        cout << "\033[33m[EVENT] Rover " << name << " hit rough terrain, damaging wheels.\033[0m\n";
        energyReserves -= 8;
        isOperational = isOperational && (energyReserves > 0);
    }
    else {
        cout << "\033[34m[EVENT] Rover " << name << " is operating within normal parameters.\033[0m\n";
    }
}

void Rover::displayStatus() const {
    cout << "--- Rover Status ---\n";
    Spacecraft::displayStatus();
}

// Satellite derived class
Satellite::Satellite(const string& id,
    const string& name,
    double weight,
    double fuelCapacity,
    int maxCrew,
    double speed,
    double energyReserves)
    : Spacecraft(id, "Satellite", name, weight, fuelCapacity, maxCrew, speed, energyReserves) {
}

void Satellite::simulateEvent() {
    int eventChance = rand() % 100;
    if (eventChance < 25) {
        cout << "\033[33m[EVENT] Satellite " << name << " solar flare disrupted communication.\033[0m\n";
        energyReserves -= 15;
        isOperational = isOperational && (energyReserves > 0);
    }
    else {
        cout << "\033[34m[EVENT] Satellite " << name << " is operating within normal parameters.\033[0m\n";
    }
}

void Satellite::displayStatus() const {
    cout << "--- Satellite Status ---\n";
    Spacecraft::displayStatus();
}
