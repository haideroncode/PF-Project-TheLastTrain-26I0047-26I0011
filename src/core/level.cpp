#include "level.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <cstring>

using namespace std ; 
// Modular implementation using primitive arrays for map parsing and verification

bool loadBuildingMap(const char* filename , char horisontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] , char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] , int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {

    ifstream inputing(filename) ; 
    if(!inputing)
        return false ; 

    char mapLines[40][MAX_LINE_LEN] ; 
    int lineCount = 0 ; 
    
    while(lineCount < 40 && inputing.getline(mapLines[lineCount] , MAX_LINE_LEN)) {

        int length = (int)strlen(mapLines[lineCount]) ; 
        if(length > 0 && mapLines[lineCount][length - 1] == '\r') {
            mapLines[lineCount][length - 1] = '\0' ; // removing \r from last 
        }

        lineCount++ ; 
    }

    for(int i = 0 ; i < lineCount ; i++) {
        cout << i << ": " << mapLines[i] << endl ; 
    }

    return true ; 
}
