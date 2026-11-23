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

    if (entityCount == 0)
    {
        cout << "This room is empty." << endl;
    }

    for (int i = 0; i < entityCount; i++)
    {
        cout << getEntityName(roomEntities[floor][room][i]) << endl;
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
            if (floors == playerFloor && rooms == playerRoom)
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