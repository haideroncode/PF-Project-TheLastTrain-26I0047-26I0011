#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft)
{
    cout << "\t\t------THE LAST TRAIN------" << endl;
    cout << "Location: Floor " << playerFloor << " Room " << playerRoom << endl;
    cout << "Energy: " << energy << "\tTime: " << time << "\tScore: " << score << endl;
    cout << "Emergency Trips: " << emergencyTripsLeft << endl;
    cout << "INVENTORY" << endl;
    if (inventoryCount == 0)
    {
        cout << "Empty" << endl;
    }
    for (int i = 0; i < inventoryCount; i++)
    {
        cout << inventory[i] << " ";
    }
    cout << endl;
}

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
{
    cout << "\t\t------ROOM DETAILS------" << endl;
    cout << "Floor " << floor << " Room " << room << endl;

    int shown = 0 ; 
    for(int i = 0 ; i < entityCount ; i++) {
        char symbol = roomEntities[floor - 1][room - 1][i] ; 

        // reveal clue by inspect command 
        if(symbol == ENT_CLUE_2 || symbol == ENT_CLUE_4 || symbol == ENT_CLUE_7) {
            continue ; 
        }

        cout << getEntityName(symbol) << endl ; 
        shown++ ; 
    }

<<<<<<< HEAD
    if(shown == 0) {
        cout << "Nothing is visible here , try 'inspect'. " << endl ; 
=======
    for (int i = 0; i < entityCount; i++)
    {
        // fixed
        cout << getEntityName(roomEntities[floor - 1][room - 1][i]) << endl;
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582
    }

}

void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    cout << "\t\t------BUILDING MAP------" << endl;

    if(playerFloor < 1 || playerFloor > NUM_FLOORS ||
       playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR)
    {
        cout << "Invalid current location." << endl;
        return;
    }

    ifstream file("./data/building.txt");

    if (!file)
    {
        cout << "Unable to open building.txt" << endl;
        return;
    }

    string line;
    string currentRoom = "F" + to_string(playerFloor) + "-R" + to_string(playerRoom);
    bool found = false;

    while (getline(file, line))
    {
        size_t position = line.find(currentRoom);

        if (position != string::npos)
        {
<<<<<<< HEAD
            if (floors + 1 == playerFloor && rooms + 1 == playerRoom)
=======
            // marking the current room on the map
            if (position > 0 && line[position - 1] == ' ')
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582
            {
                line[position - 1] = '>';
                found = true;
            }
        }

        cout << line << endl;
    }

    file.close();

    if (found)
    {
        cout << "> = YOUR CURRENT LOCATION" << endl;
    }
    else
    {
        cout << "Current Location: Floor " << playerFloor
             << " Room " << playerRoom << endl;
    }
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
    const char* objectiveNames[NUM_OBJECTIVES] = {
        "Master Key",
        "Clue 4",
        "Clue 2",
        "Clue 7",
        "Cabinet Unlocked",
        "Train Key",
        "Fuse Collected",
        "Fuse Installed",
        "Lift Pass",
        "Lift 2 Active",
        "Passenger Rescued",
        "Cat Carrier",
        "Cat Secured",
        "Train Prepared",
        "Mission Won",
        "Mission Failed"
    };

    cout << "\t\t------MISSION OBJECTIVES------" << endl;
    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        if (objectives[i])
        {
            cout << objectiveNames[i] << " [DONE]" << endl;
        }
        else
        {
            cout << objectiveNames[i] << " [PENDING]" << endl;
        }
    }
}