#include "switches.h"
#include "util.h"
#include "physics.h"

// Door lock mechanics, lifts, and cabinet verification without structures

static const char* cabinet_code = "427" ; 
// can use lift between either direction is allowed.
bool canUseLift1(int fromfloor, int tofloor) {

    bool a = fromfloor == 1 && tofloor == 2;
    bool b = fromfloor == 2 && tofloor == 1;

<<<<<<< HEAD
    bool a = fromfloor == 1 && tofloor == 2 ; 
    bool b = fromfloor == 2 && tofloor == 1 ; 

    if(a || b) 
        return true ;
    else 
        return false ; 
=======
    return a || b;
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582
}


bool canUseLift2(int fromfloor , int tofloor , bool lift2operational , int emergencytripsleft) {

    bool isSourceFloorAccessible = (fromfloor == 2 || fromfloor == 4 || fromfloor == 5) ; 

    bool isDestinationFloorAccessible = (tofloor == 2 || tofloor == 4 || tofloor == 5) ; 

    if(!isSourceFloorAccessible || !isDestinationFloorAccessible || fromfloor == tofloor) 
        return false ; 

    bool useLift2 = lift2operational || emergencytripsleft > 0;

    return useLift2 ; 
}


bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY] , int inventorycount) {

    bool hasmaterkey = hasItem(inventory , inventorycount , ENT_MASTER_KEY) ; 

    return hasmaterkey ; 
}

void updateLift2Status(bool objectives[NUM_OBJECTIVES]) {

    objectives[OBJ_LIFT2_ACTIVE] = objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS] ; 
}

bool installFuseControlPanel(char invetory[MAX_INVENTORY_CAPACITY] , int& inventoryCount , bool objectives[NUM_OBJECTIVES] , int& score) {

    bool isalreadydone = objectives[OBJ_FUSE_INSTALLED] ; 
    if(isalreadydone)
        return false ; 

    bool missingFuse = hasItem(invetory , inventoryCount , ENT_FUSE) ;

    if(!(missingFuse)) {
        return false ; 
    }

    removeItem(invetory , inventoryCount , ENT_FUSE) ; // fuse is used up 

    objectives[OBJ_FUSE_INSTALLED] = true ; 
    applyScoreDelta(score , SCORE_INSTALL_FUSE) ; // adding points 20 
    updateLift2Status(objectives) ; 

    return true ; 
}


bool verifyCabinetCode(const char* entercode , const bool objectives[NUM_OBJECTIVES]) {

    bool isempty = entercode == nullptr ; 
    if(isempty) 
        return false ; 
    
    bool isanycluemissing = (!objectives[OBJ_CLUE_4] || !objectives[OBJ_CLUE_2] || !objectives[OBJ_CLUE_7]) ; 
    
    if(isanycluemissing)
        return false ; 

        
    return stringEquals(entercode , cabinet_code) ; 
}