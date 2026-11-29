#include "level.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <cstdlib>
#include "physics.h"

using namespace std ; 
// Modular implementation using primitive arrays for map parsing and verification

bool loadBuildingMap(const char* filename , char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] , char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] , int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {

    ifstream inputing(filename) ; 
    if(!inputing)
        return false ; 


    // Initializing Arrays  
    for(int f = 0 ; f < NUM_FLOORS ; f++) {

        for(int r = 0 ; r < ROOMS_PER_FLOOR - 1 ; r++) {
            horizontalConn[f][r] = CONN_NONE ; 
        }

        for(int r = 0 ; r < ROOMS_PER_FLOOR ; r++) {

            entityCounts[f][r] = 0 ; 

            for(int e = 0 ; e < MAX_ENTITIES_PER_ROOM ; e++) {
                roomEntities[f][r][e] = ENT_NONE ; 
            }

        }
    }


    char mapLines[40][MAX_LINE_LEN] ; 
    int lineCount = 0 ; 
    while(lineCount < 40 && inputing.getline(mapLines[lineCount] , MAX_LINE_LEN)) {

        int length = (int)strlen(mapLines[lineCount]) ; 
        if(length > 0 && mapLines[lineCount][length - 1] == '\r') {
            mapLines[lineCount][length - 1] = '\0' ; // removing \r from last 
        }

        lineCount++ ; 
    }


    if(lineCount < 17) return false ; 

    for(int f = 0 ; f < NUM_FLOORS ; f++) {
        int row = 14 - 3 * f ; 

        for(int g = 0 ; g < ROOMS_PER_FLOOR - 1 ; g++) {

            int col = 20 + 12 * g ; 
            if(col >= (int)strlen(mapLines[row])) continue ; 

            char c = mapLines[row][col] ; 
            if(c == CONN_DOOR || c == CONN_WINDOW || c == CONN_LOCKED_DOOR || c == CONN_SOLID_WALL) {

                horizontalConn[f][g] = c ; 
            } 
        }

        int entity_row = row + 1 ; 

        for(int r = 0 ; r < ROOMS_PER_FLOOR ; r++) {
            int start_col = 9 + 12 * r ; 

            for(int col = start_col ; col <= start_col + 10 ; col++) {

                if(col >= (int)strlen(mapLines[entity_row])) break; 

                char c = mapLines[entity_row][col] ; 
                if(c == ' ' || c == '|') continue ; 


                if(entityCounts[f][r] < MAX_ENTITIES_PER_ROOM) {
                    roomEntities[f][r][entityCounts[f][r]] = c ; 
                    entityCounts[f][r]++ ;  
                }

            }

        }

    }


    return true ; 
}



static bool isTrue(const char* val) {
    return stringEquals(val , "YES") ; 
}

bool loadInitialState(const char* filename , int& playerFloor , int& playerRoom , int& energy , int& time , int& score , char inventory[MAX_INVENTORY_CAPACITY] , int& inventoryCount , bool objectives[NUM_OBJECTIVES] , int& emergencyTripsLeft) {

    (void)playerFloor ; 
    (void)playerRoom ; 

    ifstream input(filename) ; 
    if(!input) return false ; 

    energy = INITIAL_ENERGY ; 
    time = INITIAL_TIME ; 
    score = INITIAL_SCORE ; 
    inventoryCount = 0 ; 
    emergencyTripsLeft = 0 ; 

    
    for(int i = 0 ; i < MAX_INVENTORY_CAPACITY ; i++) {
        inventory[i] = ENT_NONE ; 
    }

    for(int i = 0 ; i < NUM_OBJECTIVES ; i++) {
        objectives[i] = false ; 
    }


    char line[MAX_LINE_LEN] ; 
    while(input.getline(line , MAX_LINE_LEN)) {

        char* colon = strchr(line , ':') ; 
        if(colon == nullptr) 
            continue ; 
        
        *colon = '\0' ; 
        char* key = line ; 
        char* value = colon + 1 ; 
        trimWhitespace(key) ; 
        trimWhitespace(value) ; 
        

        if (stringEquals(key, "INITIAL_ENERGY")) {

            energy = clampInt(atoi(value), 0, MAX_ENERGY);

        } else if (stringEquals(key, "INITIAL_TIME")) {

            time = clampInt(atoi(value), 0, MAX_TIME);
        }         

        else if (stringEquals(key, "INITIAL_SCORE"))  {

            score = clampInt(atoi(value), 0, MAX_SCORE);

        }       
        else if (stringEquals(key, "PASSENGER_RESCUED")) {
            
            objectives[OBJ_PASSENGER_RESCUED] = isTrue(value);

        }              
        else if (stringEquals(key, "CAT_RESCUED")) {

            objectives[OBJ_CAT_SECURED] = isTrue(value);

        }                 
        else if (stringEquals(key, "CABINET_UNLOCKED")) {

            objectives[OBJ_CABINET_UNLOCKED] = isTrue(value);

        }        
        else if (stringEquals(key, "TRAIN_KEY_COLLECTED")) {

            objectives[OBJ_TRAIN_KEY] = isTrue(value);

        }     
        else if (stringEquals(key, "FUSE_INSTALLED")) {

            objectives[OBJ_FUSE_INSTALLED] = isTrue(value);

        }          
        else if (stringEquals(key, "LIFT_PASS_COLLECTED")) {

            objectives[OBJ_LIFT_PASS] = isTrue(value);

        }     
        else if (stringEquals(key, "TRAIN_PREPARED")) {

            objectives[OBJ_TRAIN_PREPARED] = isTrue(value);

        } else if(stringEquals(key , "CLUES_COLLECTED")) {
            // value is "none" or a list of digit such as 4 2 
            if(!stringEquals(value , "NONE")) {

                for(int i = 0 ; value[i] != '\0' ; i++) {
                    
                    if(value[i] == ENT_CLUE_4) {
                        objectives[OBJ_CLUE_4] = true ; 
                    }

                    if(value[i] == ENT_CLUE_2) {
                        objectives[OBJ_CLUE_2] = true ; 
                    }

                    if(value[i] == ENT_CLUE_7) {
                        objectives[OBJ_CLUE_7] = true ; 
                    }

                }
            }

        } else if(stringEquals(key , "INITIAL_INVENTORY")) {

            // value is NONE or item symbol separated by commas space like < , % 
            if(!stringEquals(value, "NONE")) {

                for(int i = 0 ; value[i] != '\0' ; i++) {

                    char c = value[i] ;
                    if (c != ' ' && c != ',' && !hasItem(inventory , inventoryCount , c)) {
                        addItem(inventory , inventoryCount , c) ;
                    }
                }

            }
        }
                
    }

    return true ; 
}



bool validateStartingRoom(int startFloor , int startRoom , const char horisontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]) {

    (void)horisontalConn ; 
    
    if(startFloor < 1 || startFloor > NUM_FLOORS) 
        return false ; 
    
    if(startRoom < 1 || startRoom > ROOMS_PER_FLOOR) 
        return false ; 

    if(startFloor == 3 && startRoom >= 2) {
        return false ;
    } 

    if(startFloor == 4 && startRoom >= 3) {
        return false ; 
    }

    return true ; 
}


const char* getEntityName(char entitySymbol) {

    switch(entitySymbol) {
        case ENT_MASTER_KEY:        
            return "Master Key";
        case ENT_ENERGY_PACK:       
            return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT: 
            return "Emergency Toolkit";
        case ENT_CLUE_4:            
            return "Clue Digit 4";
        case ENT_FUSE:              
            return "Fuse";
        case ENT_CAT:               
            return "Cat";
        case ENT_CONTROL_PANEL:     
            return "Control Panel";
        case ENT_LIFT_PASS:         
            return "Lift Pass";
        case ENT_PASSENGER:         
            return "Injured Passenger";
        case ENT_MEDICAL_KIT:       
            return "Medical Kit";
        case ENT_EMERGENCY_CARD:    
            return "Emergency Access Card";
        case ENT_CLUE_2:            
            return "Clue Digit 2";
        case ENT_CLUE_7:            
            return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY: 
            return "Cabinet / Train Key";
        case ENT_CAT_CARRIER:       
            return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN: 
            return "Observation Token";
        default:                    
            return "Unknown";

    }
}