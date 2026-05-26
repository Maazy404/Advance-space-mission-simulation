#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <string>

using namespace std;

class Environment {
private:
    string planetName;
    double gravity; // m/s^2
    double temperature; // Celsius
    double radiation; // some units
    double atmosphericPressure; // kPa
    string terrainType;

public:
    Environment();
    Environment(const string& name,
        double gravity,
        double temperature,
        double radiation,
        double atmosphericPressure,
        const string& terrainType);

    void generateConditions();
    void impactOnSystems(class Spacecraft* spacecraft);
    void affectHealth(class Astronaut* astronaut);
    void simulateSolarEvent();
    void triggerEnvironmentalHazard();

    // Getters
    string getPlanetName() const;
    double getGravity() const;
    double getTemperature() const;
    double getRadiation() const;
    double getAtmosphericPressure() const;
    string getTerrainType() const;

    // Display current environment status
    void displayStatus() const;
};

#endif // ENVIRONMENT_H
