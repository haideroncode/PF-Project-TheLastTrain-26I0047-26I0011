#include "physics.h"
#include "util.h"

// Movement validation and resource adjustments without structures

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime) {

    energy = clampInt(energy + deltaEnergy, 0, MAX_ENERGY);

    time = clampInt(time + deltaTime, 0, MAX_TIME);
}

void applyScoreDelta(int& score, int deltaScore) {

<<<<<<< HEAD
    score = clampInt(score + deltaScore , 0 , MAX_SCORE) ; 
} 
=======
    score = clampInt(score + deltaScore, 0, 520);
}
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol) {

    if(inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
        return false;

    for(int i = 0; i < inventoryCount; i++) {

        if(inventory[i] == itemSymbol)
            return true;
    }

    return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol) {

    if(inventoryCount < 0 || inventoryCount >= MAX_INVENTORY_CAPACITY)
        return false; // capacity is full

    inventory[inventoryCount] = itemSymbol;
    inventoryCount++;

    return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY],
                int& inventoryCount, char itemSymbol)
{
    if(inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
        return false;

    int pos = -1;

    for(int i = 0; i < inventoryCount; i++)
    {
        if(inventory[i] == itemSymbol)
        {
            pos = i;
            break;
        }
    }

    if(pos == -1)
        return false;

    for(int i = pos; i < inventoryCount - 1; i++)
    {
        inventory[i] = inventory[i + 1];
    }

    inventory[inventoryCount - 1] = ENT_NONE;
    inventoryCount--;

    return true;
}

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& outConnType) {

    outConnType = CONN_NONE;

    // checking boundaries before accessing arrays
    if(fromF < 1 || fromF > NUM_FLOORS ||
       toF < 1 || toF > NUM_FLOORS ||
       fromR < 1 || fromR > ROOMS_PER_FLOOR ||
       toR < 1 || toR > ROOMS_PER_FLOOR) {

        return false;
    }

    if(fromF == toF) { // condition for same floor
        int differance = fromR - toR;

        if(differance != 1 && differance != -1)
            return false; // not a next door rooms

        int left;
        if(fromR < toR) {
            left = fromR;
        } else {
            left = toR;
        }

        char connection = horizontalConn[fromF - 1][left - 1];
        if(connection == CONN_DOOR || connection == CONN_WINDOW || connection == CONN_LOCKED_DOOR) {
            outConnType = connection;
            return true;
        }

        return false;
    }

    int fLow;
    if(fromF < toF)
        fLow = fromF;
    else
        fLow = toF;

    int fHigh;
    if(fromF < toF)
        fHigh = toF;
    else
        fHigh = fromF;


    if(fHigh - fLow == 1 && fromR == 1 && toR == 1 && (fLow == 1 || fLow == 2 || fLow == 4)) { // S1 S2 S3 stairs

        outConnType = CONN_STAIRS;
        return true;
    }

    if(fLow == 1 && fHigh == 2 && (fromR == 2 || fromR == 3) && (toR == 2 || toR == 3)) { // lift No 1

        outConnType = CONN_LIFT1;
        return true;
    }

    bool fromLift2 = (fromR == 4) && (fromF == 2 || fromF == 4 || fromF == 5);
    bool toLift2 = (toR == 4) && (toF == 2 || toF == 4 || toF == 5);

    if(fromLift2 && toLift2) {
        outConnType = CONN_LIFT2;
        return true;
    }


    return false;
}


bool canTraverse(int targetfloor, int targetroom, char conntype,
                 const char inventory[MAX_INVENTORY_CAPACITY],
                 int inventoryCount, int emergencytripsleft, bool lift2operational) {

    (void) targetfloor;
    (void) targetroom;

    if(conntype == CONN_DOOR || conntype == CONN_WINDOW || conntype == CONN_STAIRS || conntype == CONN_LIFT1) {
        return true; // condition for always free
    }

    if(conntype == CONN_LOCKED_DOOR) {
        return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
    }

    if(conntype == CONN_LIFT2) {
        return lift2operational || emergencytripsleft > 0;
    }

    return false;
}