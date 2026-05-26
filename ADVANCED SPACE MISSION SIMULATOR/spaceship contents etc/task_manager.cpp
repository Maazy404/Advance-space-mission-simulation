#include "task_manager.h"
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

TaskManager::TaskManager(const vector<Astronaut*>& crew)
    : astronauts(crew) {
}

void TaskManager::assignTask(const string& taskID, const string& astronautID) {
    if (taskQueue.find(taskID) == taskQueue.end()) {
        cout << "\033[31m[ERROR] Task " << taskID << " not found.\033[0m\n";
        return;
    }

    for (auto* astronaut : astronauts) {
        if (astronaut->getID() == astronautID) {
            if (taskQueue[taskID].status == "Completed") {
                cout << "\033[33m[WARNING] Task " << taskID << " already completed.\033[0m\n";
                return;
            }

            taskQueue[taskID].assignedTo = astronautID;
            taskQueue[taskID].status = "In Progress";
            currentAssignments[astronautID] = taskID;
            astronaut->assignTask(taskQueue[taskID].description);
            cout << "\033[32m[INFO] Assigned task " << taskID << " to astronaut " << astronaut->getName() << ".\033[0m\n";
            checkOverload();
            return;
        }
    }
    cout << "\033[31m[ERROR] Astronaut " << astronautID << " not found.\033[0m\n";
}

void TaskManager::completeTask(const string& taskID) {
    if (taskQueue.find(taskID) == taskQueue.end()) {
        cout << "\033[31m[ERROR] Task " << taskID << " not found.\033[0m\n";
        return;
    }
    taskQueue[taskID].status = "Completed";
    string astronautID = taskQueue[taskID].assignedTo;

    if (!astronautID.empty()) {
        currentAssignments.erase(astronautID);
        for (auto* astronaut : astronauts) {
            if (astronaut->getID() == astronautID) {
                cout << "\033[32m[INFO] Astronaut " << astronaut->getName() << " completed task: " << taskQueue[taskID].description << "\033[0m\n";
                break;
            }
        }
    }
    taskQueue[taskID].assignedTo = "";
}

void TaskManager::reassignTask(const string& taskID, const string& newAstronautID) {
    if (taskQueue.find(taskID) == taskQueue.end()) {
        cout << "\033[31m[ERROR] Task " << taskID << " not found.\033[0m\n";
        return;
    }
    string oldAstronautID = taskQueue[taskID].assignedTo;
    if (!oldAstronautID.empty()) {
        currentAssignments.erase(oldAstronautID);
    }
    assignTask(taskID, newAstronautID);
}

void TaskManager::checkOverload() {
    for (auto* astronaut : astronauts) {
        int taskCount = 0;
        for (auto& pair : taskQueue) {
            if (pair.second.assignedTo == astronaut->getID() && pair.second.status != "Completed") {
                taskCount++;
            }
        }
        if (taskCount > 3) {
            cout << "\033[33m[WARNING] Astronaut " << astronaut->getName() << " might be overloaded with " << taskCount << " tasks.\033[0m\n";
        }
        if (astronaut->getFatigue() > 80) {
            cout << "\033[33m[WARNING] Astronaut " << astronaut->getName() << " fatigue critical. Assign less tasks.\033[0m\n";
        }
    }
}

void TaskManager::addTask(const Task& task) {
    taskQueue[task.taskID] = task;
    taskDurations[task.taskID] = task.duration;
    cout << "\033[32m[INFO] Task " << task.taskID << " added: " << task.description << "\033[0m\n";
}

void TaskManager::removeTask(const string& taskID) {
    if (taskQueue.find(taskID) != taskQueue.end()) {
        taskQueue.erase(taskID);
        taskDurations.erase(taskID);
        cout << "\033[32m[INFO] Task " << taskID << " removed.\033[0m\n";
    }
}

void TaskManager::displayTasks() const {
    cout << "=== Task List ===\n";
    for (const auto& pair : taskQueue) {
        const Task& task = pair.second;
        cout << "- ID: " << task.taskID
            << ", Desc: " << task.description
            << ", Assigned to: " << (task.assignedTo.empty() ? "None" : task.assignedTo)
            << ", Status: " << task.status
            << ", Duration: " << task.duration << " mins\n";
    }
}

void TaskManager::displayAstronautTasks(const string& astronautID) const {
    cout << "=== Tasks for Astronaut " << astronautID << " ===\n";
    for (const auto& pair : taskQueue) {
        const Task& task = pair.second;
        if (task.assignedTo == astronautID) {
            cout << "- ID: " << task.taskID
                << ", Desc: " << task.description
                << ", Status: " << task.status << "\n";
        }
    }
}

vector<string> TaskManager::getPendingTasksForAstronaut(const string& astronautID) const {
    vector<string> tasks;
    for (const auto& pair : taskQueue) {
        const Task& task = pair.second;
        if (task.assignedTo == astronautID && task.status == "Pending") {
            tasks.push_back(task.taskID);
        }
    }
    return tasks;
}
