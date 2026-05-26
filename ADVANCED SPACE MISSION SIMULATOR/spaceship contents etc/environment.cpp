#include "environment.h"
#include "spacecraft.h"
#include "astronaut.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

Environment::Environment()
    : planetName("Unknown"),
    gravity(9.81),
    temperature(15),
    radiation(0),
    atmosphericPressure(101.3),
    terrainType("Unknown") {
}

Environment::Environment(const string& name,
    double gravity,
    double temperature,
    double radiation,
    double atmosphericPressure,
    const string& terrainType)
    : planetName(name),
    gravity(gravity),
    temperature(temperature),
    radiation(radiation),
    atmosphericPressure(atmosphericPressure),
    terrainType(terrainType) {
}

void Environment::generateConditions() {
    // Randomly vary environment parameters slightly
    gravity += ((rand() % 20) - 10) * 0.01; // +/- 0.1 m/s^2
    temperature += ((rand() % 15) - 7) * 0.5; // +/- 3.5 C
    radiation += ((rand() % 10) - 5) * 0.2; // +/-1 units
    if (radiation < 0) radiation = 0;

    atmosphericPressure += ((rand() % 10) - 5) * 0.1; // +/- 0.5 kPa
    if (atmosphericPressure < 0) atmosphericPressure = 0;

    // Simple terrain variation (not random here)
}

void Environment::impactOnSystems(Spacecraft* spacecraft) {
    if (spacecraft == nullptr) return;

    // gravity affects fuel consumption/energy
    spacecraft->consumeEnergy(gravity * 0.1);

    // radiation can cause system damage
    if (radiation > 5.0) {
        spacecraft->setIsOperational(false);
        cout << "\033[31m[ALERT] Radiation levels too high! Spacecraft systems affected.\033[0m\n";
    }
}

void Environment::affectHealth(Astronaut* astronaut) {
    if (astronaut == nullptr) return;

    // High or low temperature and radiation affect astronaut health
    if (temperature < -10 || temperature > 40) {
        astronaut->setHealth(astronaut->getHealth() - 5);
        cout << "\033[33m[WARNING] Extreme temperature affecting " << astronaut->getName() << "'s health.\033[0m\n";
    }

    if (radiation > 3.0) {
        astronaut->setHealth(astronaut->getHealth() - 10);
        cout << "\033[31m[WARNING] Radiation exposure affecting " << astronaut->getName() << "'s health!\033[0m\n";
    }
}

void Environment::simulateSolarEvent() {
    int chance = rand() % 100;
    if (chance < 10) {
        cout << "\033[31m[SOLAR EVENT] Solar flare detected causing increased radiation and system disturbances.\033[0m\n";
        radiation += 5.0;
    }
}

void Environment::triggerEnvironmentalHazard() {
    int chance = rand() % 100;
    if (chance < 15) {
        cout << "\033[33m[HAZARD] Unexpected environmental hazard: Meteor Shower!\033[0m\n";
    }
}

string Environment::getPlanetName() const {
    return planetName;
}

double Environment::getGravity() const {
    return gravity;
}

double Environment::getTemperature() const {
    return temperature;
}

double Environment::getRadiation() const {
    return radiation;
}

double Environment::getAtmosphericPressure() const {
    return atmosphericPressure;
}

string Environment::getTerrainType() const {
    return terrainType;
}

void Environment::displayStatus() const {
    cout << "=== Environment Status ===\n"
        << "Planet: " << planetName << "\n"
        << "Gravity: " << gravity << " m/s^2\n"
        << "Temperature: " << temperature << " C\n"
        << "Radiation: " << radiation << "\n"
        << "Atmospheric Pressure: " << atmosphericPressure << " kPa\n"
        << "Terrain: " << terrainType << endl;
}
