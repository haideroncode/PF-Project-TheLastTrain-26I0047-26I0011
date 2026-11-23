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