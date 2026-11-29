
#include "logger.h"
#include "util.h"
#include <iostream>
#include <fstream>
using namespace std;

void writeGameSummaryReport(const char* filename,
int score, int remainingEnergy, int remainingTime,
const bool objectives[NUM_OBJECTIVES], bool victory)
{
ofstream file;
file.open(filename);

if (!file.is_open())
{
cout << "Error: Could not open file.\n";
return;
}

file << "THE LAST TRAIN - GAME SUMMARY" << endl;
file << "Final Score: " << score << endl;
file << "Remaining Energy: " << remainingEnergy << endl;
file << "Remaining Time: " << remainingTime << endl;

const char* objectiveNames[NUM_OBJECTIVES] =
{
"Master Key", "Clue 4", "Clue 2", "Clue 7",
"Cabinet Unlocked", "Train Key", "Fuse Collected",
"Fuse Installed", "Lift Pass", "Lift 2 Active",
"Passenger Rescued", "Cat Carrier", "Cat Secured",
"Train Prepared", "Mission Won", "Mission Failed"
};

file << "\nMISSION OBJECTIVES" << endl;

for (int i = 0; i < NUM_OBJECTIVES; i++)
{
if (objectives[i])
{
file << objectiveNames[i] << " [DONE]" << endl;
}
else
{
file << objectiveNames[i] << " [PENDING]" << endl;
}
}

if (victory)
{
file << "\nRESULT: VICTORY" << endl;
}
else
{
file << "\nRESULT: FAILURE" << endl;
}

file.close();
}


bool saveGameStateToFile(const char* filename,
int playerFloor, int playerRoom,
int energy, int time, int score,
const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
if (playerFloor < 1 || playerFloor > NUM_FLOORS ||
playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR ||
energy < 0 || energy > MAX_ENERGY ||
time < 0 || time > MAX_TIME ||
score < 0 || inventoryCount < 0 ||
inventoryCount > MAX_INVENTORY_CAPACITY ||
emergencyTripsLeft < 0)
{
cout << "Error: Invalid game data. Cannot save.\n";
return false;
}

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
if (entityCounts[f][r] < 0 ||
    entityCounts[f][r] > MAX_ENTITIES_PER_ROOM)
{
    cout << "Error: Invalid entity count.\n";
    return false;
}
}
}

ofstream file;
file.open(filename);

if (!file.is_open())
{
cout << "Error: Could not open save file.\n";
return false;
}

file << playerFloor << endl;
file << playerRoom << endl;
file << energy << endl;
file << time << endl;
file << score << endl;
file << inventoryCount << endl;

for (int i = 0; i < inventoryCount; i++)
{
file << inventory[i] << " ";
}

file << endl;

for (int i = 0; i < NUM_OBJECTIVES; i++)
{
file << objectives[i] << " ";
}

file << endl;
file << emergencyTripsLeft << endl;

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
file << entityCounts[f][r] << " ";
}

file << endl;
}

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
for (int e = 0; e < entityCounts[f][r]; e++)
{
    file << roomEntities[f][r][e] << " ";
}

file << endl;
}
}

file.close();

if (!file)
{
cout << "Error: Could not save game properly.\n";
return false;
}

return true;
}


bool loadGameStateFromFile(const char* filename,
int& playerFloor, int& playerRoom,
int& energy, int& time, int& score,
char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
ifstream file;
file.open(filename);

if (!file.is_open())
{
cout << "Error: Could not open save file.\n";
return false;
}

int loadedFloor, loadedRoom, loadedEnergy, loadedTime, loadedScore;
int loadedInventoryCount, loadedEmergencyTrips;

if (!(file >> loadedFloor >> loadedRoom >> loadedEnergy >> loadedTime >> loadedScore))
{
file.close();
return false;
}

if (loadedFloor < 1 || loadedFloor > NUM_FLOORS ||
loadedRoom < 1 || loadedRoom > ROOMS_PER_FLOOR ||
loadedEnergy < 0 || loadedEnergy > MAX_ENERGY ||
loadedTime < 0 || loadedTime > MAX_TIME ||
loadedScore < 0)
{
file.close();
return false;
}

if (!(file >> loadedInventoryCount))
{
file.close();
return false;
}

if (loadedInventoryCount < 0 || loadedInventoryCount > MAX_INVENTORY_CAPACITY)
{
file.close();
return false;
}

char loadedInventory[MAX_INVENTORY_CAPACITY];

for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
{
loadedInventory[i] = ENT_NONE;
}

for (int i = 0; i < loadedInventoryCount; i++)
{
if (!(file >> loadedInventory[i]))
{
file.close();
return false;
}
}

bool loadedObjectives[NUM_OBJECTIVES];

for (int i = 0; i < NUM_OBJECTIVES; i++)
{
int value;

if (!(file >> value) || (value != 0 && value != 1))
{
file.close();
return false;
}

loadedObjectives[i] = value;
}

if (!(file >> loadedEmergencyTrips) || loadedEmergencyTrips < 0)
{
file.close();
return false;
}

int loadedEntityCounts[NUM_FLOORS][ROOMS_PER_FLOOR];

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
if (!(file >> loadedEntityCounts[f][r]))
{
    file.close();
    return false;
}

if (loadedEntityCounts[f][r] < 0 ||
    loadedEntityCounts[f][r] > MAX_ENTITIES_PER_ROOM)
{
    file.close();
    return false;
}
}
}

char loadedRoomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
{
    loadedRoomEntities[f][r][e] = ENT_NONE;
}

for (int e = 0; e < loadedEntityCounts[f][r]; e++)
{
    if (!(file >> loadedRoomEntities[f][r][e]))
    {
        file.close();
        return false;
    }
}
}
}

file.close();

playerFloor = loadedFloor;
playerRoom = loadedRoom;
energy = loadedEnergy;
time = loadedTime;
score = loadedScore;
inventoryCount = loadedInventoryCount;
emergencyTripsLeft = loadedEmergencyTrips;

for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
{
inventory[i] = loadedInventory[i];
}

for (int i = 0; i < NUM_OBJECTIVES; i++)
{
objectives[i] = loadedObjectives[i];
}

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
entityCounts[f][r] = loadedEntityCounts[f][r];

for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
{
    roomEntities[f][r][e] = loadedRoomEntities[f][r][e];
}
}
}

return true;
}
