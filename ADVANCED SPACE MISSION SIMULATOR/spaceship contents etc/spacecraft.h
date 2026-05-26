#ifndef SPACECRAFT_H
#define SPACECRAFT_H

#include <string>
#include <iostream>

using namespace std;

class Spacecraft {
protected:
    string id;
    string type;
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
    Spacecraft();
    Spacecraft(const string& id,
        const string& type,
        const string& name,
        double weight,
        double fuelCapacity,
        int maxCrew,
        double speed,
        double energyReserves);

    virtual ~Spacecraft() {}

    virtual void launch();
    virtual double calculateFuelUsage(double distance);
    virtual void updateDistance(double distance);
    virtual void refuel(double amount);
    virtual void consumeEnergy(double amount);
    virtual bool checkSystemHealth();
    virtual void simulateEnvironmentImpact(double gravity, double radiation);
    virtual void simulateEvent(); // virtual for derived classes

    // getters
    string getID() const;
    string getType() const;
    string getName() const;
    double getWeight() const;
    double getFuelCapacity() const;
    double getFuelRemaining() const;
    double getSpeed() const;
    double getEnergyReserves() const;
    int getMaxCrew() const;
    double getDistanceTravelled() const;
    bool getIsOperational() const;

    // setters
    void setFuelRemaining(double fuel);
    void setEnergyReserves(double energy);
    void setIsOperational(bool state);

    // display status
    virtual void displayStatus() const;
};

// Derived classes

class Shuttle : public Spacecraft {
public:
    Shuttle(const string& id,
        const string& name,
        double weight,
        double fuelCapacity,
        int maxCrew,
        double speed,
        double energyReserves);
    void simulateEvent() override;
    void displayStatus() const override;
};

class Rover : public Spacecraft {
public:
    Rover(const string& id,
        const string& name,
        double weight,
        double fuelCapacity,
        int maxCrew,
        double speed,
        double energyReserves);
    void simulateEvent() override;
    void displayStatus() const override;
};

class Satellite : public Spacecraft {
public:
    Satellite(const string& id,
        const string& name,
        double weight,
        double fuelCapacity,
        int maxCrew,
        double speed,
        double energyReserves);
    void simulateEvent() override;
    void displayStatus() const override;
};

#endif 
