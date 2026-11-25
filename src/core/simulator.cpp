#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>

using namespace std ; 

// Modular simulation loop using primitive variables


// is game over or not 
bool checkEndConditions(int energy , int time , const bool objectives[NUM_OBJECTIVES]) {

    if(objectives[OBJ_MISSION_WON] || energy <= 0 || time <= 0) {

        return true ; 
    } else {

        return false ; 
    }

}


// apply the cost of each move according to it's type 
// static so that can not use in other files 
static void getmovecost(char conntype , int& deltaenergy , int& deltatime) {

    switch(conntype) {
    case CONN_WINDOW:
        deltaenergy = COST_MOVE_WINDOW_ENERGY ; 
        deltatime = COST_MOVE_WINDOW_TIME ; 
        break ;

    case (CONN_LIFT1 || CONN_LIFT2): 
        deltaenergy = COST_MOVE_LIFT_ENERGY ; 
        deltatime = COST_MOVE_LIFT_TIME ; 
        break ; 

    default:
        deltaenergy = COST_MOVE_ORDINARY_ENERGY ; 
        deltatime = COST_MOVE_LIFT_TIME ; 
        break ;
    }

}


bool handleMoveCommand(int targetfloor , int targetroom , int& currentfloor , int& currentroom , int& energy , int& time , const char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] , const char inventory[MAX_INVENTORY_CAPACITY] , int inventoryCount , int& emergenytripleft , bool lift2operational) {

    char conntype = CONN_NONE ; 

    // no direct connection between floor's rooms
    bool hasdirectconnection = isDirectlyConnected(currentfloor , currentroom , targetfloor , targetroom , horizontalconn , conntype) ; 

    if(!hasdirectconnection) {
        cout << "You can not go to F" << targetfloor << "-R" << targetroom << " directly from F" << currentfloor << "-R" << currentroom << ".\n" ; 

        return false ; 
    }

    // checking can player reach distination 
    bool canreachdestination = canTraverse(targetfloor , targetroom , conntype , inventory , inventoryCount , emergenytripleft , lift2operational) ; 

    if(!canreachdestination) {

        // why player is not able to reach 
        if(conntype == CONN_LOCKED_DOOR) {
            cout << "door is locked. you need the maste key." << endl ; 
        } else {
            cout << "lift 2 is not working , insall the Fuse get the lift pass , or use an emergency trip.\n" ; 
        }

        return false ; 
    }


    int changeinenergy = 0 , changeintime = 0 ; 
    getmovecost(conntype , changeinenergy , changeintime) ; 
    applyResourceDelta(energy , time , changeinenergy , changeintime) ; 

    if(conntype == CONN_LIFT2 && !lift2operational) {
        emergenytripleft-- ; // using one emergency trip 
    }

    // changing position of the player 
    currentfloor = targetfloor ; 
    currentroom = targetroom ; 

    cout << "You moved to F" << currentfloor << "-R" << currentroom << " (energy " << changeinenergy << ", time " << changeinenergy << ")." << endl ; 

    return true ; 
}


