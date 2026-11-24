#include "physics.h"
#include "util.h"

// Movement validation and resource adjustments without structures

void applyResourceDelta(int& energy , int& time , int deltaEnergy , int deltaTime) {

    energy = clampInt(energy + deltaEnergy , 0 , MAX_ENERGY) ; 

    time = clampInt(time + deltaTime , 0 , MAX_TIME) ; 
}

void applyScoreDelta(int& score , int deltaScore) {

    score = clampInt(score + deltaScore , 0 , 520) ; 
} 

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY] , int inventoryCount , char itemSymbol) {

    for(int i = 0 ; i < inventoryCount ; i++) {

        if(inventory[i] == itemSymbol) 
            return true ; 
    }
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY] , int& inventoryCount , char itemSymbol) {

    if(inventoryCount >= MAX_INVENTORY_CAPACITY) 
        return false ; // capacity is full 
    
    inventory[inventoryCount] = itemSymbol ; 
    inventoryCount++ ; 

    return true ; 
}


bool removeItem(char inventory[MAX_INVENTORY_CAPACITY] , int& inventoryCount , char itemSymbol) {

    int pos = -1 ; 
    for(int i = 0 ; i < inventoryCount ; i++) {

        if(inventory[i] == itemSymbol) {
            pos = i ; 
            break ; 
        }

        if(pos == -1)
            return false ; 

        for(int i = pos ; i < inventoryCount - 1 ; i++) {
            inventory[i] = inventory[i + 1] ; 
        }

    }

       inventory[inventoryCount - 1] = ENT_NONE ; 
        inventoryCount-- ; 

        return true ; 
}