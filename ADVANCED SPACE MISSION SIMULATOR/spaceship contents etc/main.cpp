#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <limits>
#include <thread>
#include <chrono>

#include "spacecraft.h"
#include "astronaut.h"
#include "mission.h"
#include "environment.h"
#include "control_center.h"
#include "file_handler.h"
#include "task_manager.h"

using namespace std;

// Utility function to pause until user presses enter
void waitForEnter() {
    cout << "Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Display a loading bar
void displayLoadingBar(int percentage) {
    int width = 50;
    int pos = (percentage * width) / 100;
    cout << "[";
    for (int i = 0; i < width; ++i) {
        if (i < pos) cout << "=";
        else if (i == pos) cout << ">";
        else cout << " ";
    }
    cout << "] " << percentage << " %\r";
    cout.flush();
}

// Simple blinking cursor simulation
void blinkingCursor(int durationMs) {
    for (int i = 0; i < durationMs / 500; i++) {
        cout << "_\r";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(250));
        cout << " \r";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(250));
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    vector<Spacecraft*> spacecrafts;
    vector<Astronaut*> astronauts;
    vector<Mission*> missions;

    ControlCenter controlCenter;

    // Load predefined resources
    FileHandler::loadSpacecrafts("data/spacecrafts.txt", spacecrafts);
    FileHandler::loadAstronauts("data/crew_roster.txt", astronauts);

    TaskManager* taskManager = nullptr;

    Environment environment("Mars", 3.71, -20, 0.5, 0.6, "Rocky Terrain");

    cout << "\033[36m=== Advanced Space Simulator ===\033[0m\n";

    bool running = true;
    while (running) {
        cout << "\nMain Menu:\n";
        cout << "1. Load/Create Mission\n";
        cout << "2. View/Edit Spacecrafts\n";
        cout << "3. View/Edit Astronauts\n";
        cout << "4. Add New Celestial Destination\n";
        cout << "5. Run Simulation\n";
        cout << "6. View Mission Logs/Reports\n";
        cout << "7. Exit and Save State\n";
        cout << "Enter choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\033[31mInvalid input! Please enter a number.\033[0m\n";
            continue;
        }

        cin.ignore();  // consume newline

        switch (choice) {
        case 1: {
            cout << "Creating a new mission...\n";
            // For brevity: create a simple mission by selecting spacecraft and astronauts
            if (spacecrafts.empty() || astronauts.empty()) {
                cout << "\033[31mNo available spacecrafts or astronauts to create missions.\033[0m\n";
                break;
            }

            string missionID;
            cout << "Enter mission ID: ";
            getline(cin, missionID);

            string dest = environment.getPlanetName();

            Spacecraft* chosenCraft = spacecrafts[0]; // simplistic selection
            vector<Astronaut*> missionCrew{ astronauts.begin(), astronauts.begin() + (min(3, (int)astronauts.size())) };

            Mission* newMission = new Mission(missionID, dest, 1000000.0, chosenCraft, missionCrew);

            missions.push_back(newMission);
            controlCenter.addMission(newMission);
            taskManager = new TaskManager(missionCrew);

            cout << "\033[32mMission created and added.\033[0m\n";
            waitForEnter();
            break;
        }
        case 2: {
            cout << "Spacecraft List:\n";
            for (size_t i = 0; i < spacecrafts.size(); ++i) {
                cout << i + 1 << ". " << spacecrafts[i]->getName() << " (" << spacecrafts[i]->getType() << ")\n";
            }
            waitForEnter();
            break;
        }
        case 3: {
            cout << "Astronaut List:\n";
            for (size_t i = 0; i < astronauts.size(); ++i) {
                cout << i + 1 << ". " << astronauts[i]->getName() << " - " << astronauts[i]->getRole() << "\n";
            }
            waitForEnter();
            break;
        }
        case 4: {
            cout << "Add New Celestial Destination (Not Implemented Fully)\n";
            waitForEnter();
            break;
        }
        case 5: {
            if (missions.empty()) {
                cout << "\033[31mNo mission loaded. Create a mission first.\033[0m\n";
                break;
            }
            // Run simulation for all missions one step
            for (auto& mission : missions) {
                mission->simulatePhase();
                mission->checkResourceLevels();
            }
            waitForEnter();
            break;
        }
        case 6: {
            if (missions.empty()) {
                cout << "\033[31mNo missions available.\033[0m\n";
                break;
            }
            for (const auto& mission : missions) {
                controlCenter.replayLogs(mission->getMissionID());
            }
            waitForEnter();
            break;
        }
        case 7: {
            cout << "\033[33mSaving data and exiting...\033[0m\n";
            FileHandler::saveSpacecrafts("data/spacecrafts.txt", spacecrafts);
            FileHandler::saveAstronauts("data/crew_roster.txt", astronauts);
            // Additional save mission and logs omitted for brevity
            running = false;
            break;
        }
        default:
            cout << "\033[31mInvalid option. Try again.\033[0m\n";
            break;
        }
    }

    // Cleanup
    for (auto sc : spacecrafts) delete sc;
    for (auto as : astronauts) delete as;
    for (auto m : missions) delete m;
    delete taskManager;

    cout << "\033[32mGoodbye!\033[0m\n";
    return 0;
}
