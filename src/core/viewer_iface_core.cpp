#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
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

    if(shown == 0) {
        cout << "Nothing is visible here , try 'inspect'. " << endl ; 
    }

}
void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    cout << "\t\t------BUILDING MAP------" << endl;
    for (int floors = 0; floors < NUM_FLOORS; floors++)
    {
        cout << "Floor " << floors + 1 << ": ";
        for (int rooms = 0; rooms < ROOMS_PER_FLOOR; rooms++)
        {
            if (floors + 1 == playerFloor && rooms + 1 == playerRoom)
            {
                cout << "[YOU] ";
            }
            else
            {
                cout << rooms + 1 << " ";
            }
        }
        cout << endl;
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