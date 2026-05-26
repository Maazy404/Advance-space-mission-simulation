#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include <string>
#include <vector>
#include <map>
#include "astronaut.h"
#include <queue>

using namespace std;

struct Task {
    string taskID;
    string description;
    string assignedTo;  // astronaut ID
    string status;      // Pending, In Progress, Completed
    int duration;       // in minutes or other units

    // Default constructor
    Task()
        : taskID(""), description(""), assignedTo(""), status("Pending"), duration(0) {
    }

    // Parameterized constructor
    Task(const string& id, const string& desc, int dur)
        : taskID(id), description(desc), assignedTo(""), status("Pending"), duration(dur) {
    }
};

class TaskManager {
private:
    map<string, Task> taskQueue; // taskID -> Task
    map<string, string> currentAssignments; // astronautID -> taskID
    map<string, int> taskDurations;  // taskID -> duration
    vector<Astronaut*> astronauts;

public:
    TaskManager(const vector<Astronaut*>& crew);

    void assignTask(const string& taskID, const string& astronautID);
    void completeTask(const string& taskID);
    void reassignTask(const string& taskID, const string& newAstronautID);
    void checkOverload();
    void addTask(const Task& task);
    void removeTask(const string& taskID);
    void displayTasks() const;
    void displayAstronautTasks(const string& astronautID) const;
    vector<string> getPendingTasksForAstronaut(const string& astronautID) const;
};

#endif // TASK_MANAGER_H
