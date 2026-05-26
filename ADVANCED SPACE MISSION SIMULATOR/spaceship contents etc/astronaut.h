#ifndef ASTRONAUT_H
#define ASTRONAUT_H

#include <string>
#include <vector>

using namespace std;

class Astronaut {
protected:
    string id;
    string name;
    string role;
    int skillLevel;
    int fatigue;
    int health;
    int energy;
    bool onDuty;
    vector<string> taskQueue;

public:
    Astronaut();
    Astronaut(const string& id,
        const string& name,
        const string& role,
        int skillLevel);

    virtual ~Astronaut() {}

    virtual void performTask(const string& task);
    virtual void rest();
    virtual void updateFatigue(int amount);
    virtual void monitorHealth();
    virtual void assignTask(const string& task);
    virtual void reportStatus() const;

    // Getters
    string getID() const;
    string getName() const;
    string getRole() const;
    int getSkillLevel() const;
    int getFatigue() const;
    int getHealth() const;
    int getEnergy() const;
    bool isOnDuty() const;

    // Setters
    void setFatigue(int fatigue);
    void setHealth(int health);
    void setEnergy(int energy);
    void setOnDuty(bool onDuty);
};

// Derived classes

class Pilot : public Astronaut {
public:
    Pilot(const string& id, const string& name);
    void performTask(const string& task) override;
    void reportStatus() const override;
};

class Engineer : public Astronaut {
public:
    Engineer(const string& id, const string& name);
    void performTask(const string& task) override;
    void reportStatus() const override;
};

class Scientist : public Astronaut {
public:
    Scientist(const string& id, const string& name);
    void performTask(const string& task) override;
    void reportStatus() const override;
};

#endif 
