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

// temporary copies , the real game state is changed only if whole file is valid 
int tarfloor , tarroom , tarenergy , tartime , tarscore , tarinvcount , tartrips ; 
char tarinv[MAX_INVENTORY_CAPACITY] ; 
bool tarobj[NUM_OBJECTIVES] ; 
int tarcounts[NUM_FLOORS][ROOMS_PER_FLOOR] ; 
char tarent[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] ; 

if (!(file >> tarfloor >> tarroom >> tarenergy >> tartime >> tarscore >> tarinvcount))
{
return false;
}

// range check so no array is used out of bounds later 
if(tarfloor < 1 || tarfloor > NUM_FLOORS || tarroom < 1 || tarroom > ROOMS_PER_FLOOR) {
    return false ; 
}

if(tarenergy < 1 || tarenergy > MAX_ENERGY || tartime < 1 || tartime > MAX_TIME){

    return false;
}

if (tarscore < 0 || tarscore > MAX_SCORE)
    return false;
if (tarinvcount < 0 || tarinvcount > MAX_INVENTORY_CAPACITY)
    return false;


for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
{
tarinv[i] = ENT_NONE;
}
for (int i = 0; i < tarinvcount; i++)
{
if (!(file >> tarinv[i]))
return false;
}

for (int i = 0; i < NUM_OBJECTIVES; i++)
{
int value;
if (!(file >> value) || (value != 0 && value != 1))
return false;
tarobj[i] = (value == 1);
}

if (!(file >> tartrips) || tartrips < 0 || tartrips > EMERGENCY_TRIPS_GRANTED)
return false;

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
if (!(file >> tarcounts[f][r]))
return false;
if (tarcounts[f][r] < 0 || tarcounts[f][r] > MAX_ENTITIES_PER_ROOM)
return false;
}
}

for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
{
tarent[f][r][e] = ENT_NONE;
}
for (int e = 0; e < tarcounts[f][r]; e++)
{
if (!(file >> tarent[f][r][e]))
return false;
}
}
}

// everything is valid: coping into the real game state
playerFloor = tarfloor;
playerRoom = tarroom;
energy = tarenergy;
time = tartime;
score = tarscore;
inventoryCount = tarinvcount;
emergencyTripsLeft = tartrips;
for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
{
inventory[i] = tarinv[i];
}
for (int i = 0; i < NUM_OBJECTIVES; i++)
{
objectives[i] = tarobj[i];
}
for (int f = 0; f < NUM_FLOORS; f++)
{
for (int r = 0; r < ROOMS_PER_FLOOR; r++)
{
entityCounts[f][r] = tarcounts[f][r];
for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
{
roomEntities[f][r][e] = tarent[f][r][e];
}
}
}
return true;

}


void appendSessionAudit(const char* filename , const char auditlog[MAX_AUDIT_ENTRIES][MAX_LINE_LEN] , int auditcount) {

    ofstream file(filename , ios::app) ; // adding at the end 

    if(!file.is_open()) {
        cout << "could not open summary file for the audit" << endl ;
        return ; 
    }

    file << "\nSESSION AUDIT (" << auditcount << " entires)" << endl ; 
    file << " # command  ---> room energy time score" << endl ; 

    for(int i = 0 ; i < auditcount ; i++) {
        file << auditlog[i] << endl ; 
    }

    if(auditcount == MAX_AUDIT_ENTRIES) {
        file << "(audit full, later commands not recorded)" << endl;    
    }
}