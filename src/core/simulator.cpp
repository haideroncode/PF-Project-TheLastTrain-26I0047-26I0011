#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std;

// Modular simulation loop using primitive variables


// is game over or not
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]) {

    if(objectives[OBJ_MISSION_WON] || energy <= 0 || time <= 0) {

        return true;
    } else {

        return false;
    }

}




// apply the cost of each move according to it's type
// static so that can not use in other files
static void getmovecost(char conntype, int& deltaenergy, int& deltatime) {

    switch(conntype) {
    case CONN_WINDOW:
        deltaenergy = COST_MOVE_WINDOW_ENERGY;
        deltatime = COST_MOVE_WINDOW_TIME;
        break;

    case CONN_LIFT1:
    case CONN_LIFT2:
        deltaenergy = COST_MOVE_LIFT_ENERGY;
        deltatime = COST_MOVE_LIFT_TIME;
        break;

    default:
        deltaenergy = COST_MOVE_ORDINARY_ENERGY;
        deltatime = COST_MOVE_ORDINARY_TIME;
        break;
    }

}


bool handleMoveCommand(int targetfloor, int targetroom, int& currentfloor, int& currentroom, int& energy, int& time, const char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int& emergenytripleft, bool lift2operational) {

<<<<<<< HEAD
    // reject rooms that are outside the building 
    if(targetfloor < 1 || targetfloor > NUM_FLOORS || targetroom < 1 || targetroom > ROOMS_PER_FLOOR) {
        cout << "Invalid room.Floors are 1 to 5 and rooms are 1 to 4" << endl ; 
        return false ;
    }

    char conntype = CONN_NONE ; 
=======
    char conntype = CONN_NONE;
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582

    // no direct connection between floor's rooms
    bool hasdirectconnection = isDirectlyConnected(currentfloor, currentroom, targetfloor, targetroom, horizontalconn, conntype);

    if(!hasdirectconnection) {
        cout << "You can not go to F" << targetfloor << "-R" << targetroom << " directly from F" << currentfloor << "-R" << currentroom << ".\n";

        return false;
    }

    // checking can player reach distination
    bool canreachdestination = canTraverse(targetfloor, targetroom, conntype, inventory, inventoryCount, emergenytripleft, lift2operational);

    if(!canreachdestination) {

        // why player is not able to reach
        if(conntype == CONN_LOCKED_DOOR) {
            cout << "door is locked. you need the maste key." << endl;
        } else {
            cout << "lift 2 is not working , insall the Fuse get the lift pass , or use an emergency trip.\n";
        }

        return false;
    }


    int changeinenergy = 0, changeintime = 0;
    getmovecost(conntype, changeinenergy, changeintime);
    applyResourceDelta(energy, time, changeinenergy, changeintime);

    if(conntype == CONN_LIFT2 && !lift2operational) {
        emergenytripleft--; // using one emergency trip
    }

    // changing position of the player
    currentfloor = targetfloor;
    currentroom = targetroom;

    cout << "You moved to F" << currentfloor << "-R" << currentroom << " (energy " << changeinenergy << ", time " << changeintime << ")." << endl;

    return true;
}


// finding digits clues
static int clueobjectiveindex(char sym) {

    switch(sym) {
        case ENT_CLUE_2:
            return OBJ_CLUE_2;

        case ENT_CLUE_4:
            return OBJ_CLUE_4;

        case ENT_CLUE_7:
            return OBJ_CLUE_7;

        default:
            return -1; // found not a digit clue
    }
}

bool handleInspectCommand(int currfloor, int currroom, int& energy, int& time, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entitycount, bool objectives[NUM_OBJECTIVES], int& score) {

    // checking boundries of current floor and current room
    if(currfloor < 1 || currfloor > NUM_FLOORS || currroom < 1 || currroom > ROOMS_PER_FLOOR) {

        cout << "Location is not vaild" << endl;
        return false;
    }

    // keeping the entity count is room max limits
    if(entitycount > MAX_ENTITIES_PER_ROOM) {

        entitycount = MAX_ENTITIES_PER_ROOM;
    }

    if(entitycount < 0) {
        entitycount = 0;
    }

    applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);

    cout << "you are inspecting F" << currfloor << "-R" << currroom << ":" << endl;

    if(entitycount <= 0) {
        cout << "there is nothing" << endl;
        return true;
    }


    for(int i = 0; i < entitycount; i++) {

        char symbol = roomEntities[currfloor - 1][currroom - 1][i];
        cout << symbol << " " << getEntityName(symbol) << endl;

        int clue = clueobjectiveindex(symbol);
        // must vaild clue and not already discovered
        if(clue != -1 && !objectives[clue]) {
            objectives[clue] = true; // player discover the clue
            applyScoreDelta(score, SCORE_CLUE_FOUND); // updating score
            cout << "discovered the clue digit ( +" << SCORE_CLUE_FOUND << " points )" << endl;
        }
    }

    return true;
}


bool handleCollectCommand(char itemsymbol, int currfloor, int currroom, int& energy, int& time, int& score, char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entitycount, char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, bool objective[NUM_OBJECTIVES]) {

    // checking boundaries of curr floor and room
    if(currfloor < 1 || currroom < 1 || currroom > ROOMS_PER_FLOOR || currfloor > NUM_FLOORS) {

        cout << "location is not valid" << endl;
        return false;
    }

    // entity count must be within room limits
    if(entitycount < 0) {
        cout << "Invalid entity count" << endl;
        return false;
    }

    // keeping the entity count within the max limit
    if(entitycount > MAX_ENTITIES_PER_ROOM) {

        entitycount = MAX_ENTITIES_PER_ROOM;
    }

    // checking whether requested item is collectible
    bool iscollectiable = false;
    if(itemsymbol == ENT_MASTER_KEY || itemsymbol == ENT_FUSE || itemsymbol == ENT_LIFT_PASS || itemsymbol == ENT_MEDICAL_KIT || itemsymbol == ENT_EMERGENCY_CARD || itemsymbol == ENT_CAT_CARRIER || itemsymbol == ENT_CABINET_TRAIN_KEY) {
        iscollectiable = true;
    }

    bool specialitem = false;
    if(itemsymbol == ENT_ENERGY_PACK || itemsymbol == ENT_EMERGENCY_TOOLKIT || itemsymbol == ENT_OBSERVATION_TOKEN) {
        specialitem = true;
    }

    if(!iscollectiable && !specialitem) {
        cout << "that entity can't be collected" << endl;
        return false;
    }


    // searching for requested item in current room
    int itemindex = -1;
    for(int i = 0; i < entitycount; i++) {

        if(roomentities[currfloor - 1][currroom - 1][i] == itemsymbol) {
            itemindex = i;
            break;
        }
    }

    if(itemindex == -1) {
        cout << "item is not present in room" << endl;
        return false;
    }

<<<<<<< HEAD
    // train key is inside locked cabinet 
    if(itemsymbol == ENT_CABINET_TRAIN_KEY && !objective[OBJ_CABINET_UNLOCKED]) {
        cout << "cabinet is locked , enter the code first" << endl ; 
        return false ; 
    }

    // item is already in inventory ? 
    if(iscollectiable && hasItem(inventory , inventorycount , itemsymbol)) {

        cout << "already contain this item" << endl ; 
        return false ; 
=======
    // Check whether the cabinet is unlocked before collecting the train key
    if(itemsymbol == ENT_CABINET_TRAIN_KEY && !objective[OBJ_CABINET_UNLOCKED]) {
        cout << "The cabinet is locked. Enter the code first." << endl;
        return false;
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582
    }

    // item is already in inventory ?
    if(iscollectiable && hasItem(inventory, inventorycount, itemsymbol)) {

        cout << "already contain this item" << endl;
        return false;
    }

    // check capacitty of inetory beofe adding
    if(iscollectiable && inventorycount >= MAX_INVENTORY_CAPACITY) {
        cout << "inventory is full " << endl;
        return false;
    }

    // adding inventory items
    if(iscollectiable) {

        bool added = addItem(inventory, inventorycount, itemsymbol);
        if(!added) {
            cout << "Not able to collect the item" << endl;
            return false;
        }
    }

    // apply the cost of picking normal items
    applyResourceDelta(energy, time, -1, -1);

    // apply bounses for special items
    switch(itemsymbol) {

        case ENT_ENERGY_PACK:
            applyResourceDelta(energy, time, 25, 0);
            cout << "Pack of energy collected (+25 energy)" << endl;
            break;

        case ENT_EMERGENCY_TOOLKIT:
            applyResourceDelta(energy, time, 15, 0);
            cout << "emergency toolkit collected ( +15 energy)" << endl;
            break;

        case ENT_OBSERVATION_TOKEN:
            applyResourceDelta(energy, time, 0, 15);
            cout << "observation token collected ( +15 time)" << endl;
            break;

        case ENT_MASTER_KEY:
            objective[OBJ_MASTER_KEY] = true;
            applyScoreDelta(score, SCORE_KEY_COLLECT);
            cout << "Master Key collected (+" << SCORE_KEY_COLLECT << " points)" << endl;
            break;

        case ENT_FUSE:
            objective[OBJ_FUSE_COLLECTED] = true;
            cout << "Fuse collected" << endl;
            break;

        case ENT_LIFT_PASS:
            objective[OBJ_LIFT_PASS] = true;
            applyScoreDelta(score, SCORE_LIFT_PASS);
            updateLift2Status(objective);
            cout << "Lift Pass collected (+" << SCORE_LIFT_PASS << " points)" << endl;
            break;

        case ENT_CAT_CARRIER:
            objective[OBJ_CAT_CARRIER] = true;
            cout << "Cat Carrier collected" << endl;
            break;

        case ENT_CABINET_TRAIN_KEY:
            objective[OBJ_TRAIN_KEY] = true;
            applyScoreDelta(score, SCORE_TRAIN_KEY);
            cout << "Train Key collected (+" << SCORE_TRAIN_KEY << " points)" << endl;
            break;

        default:
            cout << getEntityName(itemsymbol) << " collected successfully" << endl;
    }


    // removing the item which has been collected from the room
    for(int i = itemindex; i < entitycount - 1; i++) {

        roomentities[currfloor - 1][currroom - 1][i] = roomentities[currfloor - 1][currroom - 1][i + 1];
    }

    roomentities[currfloor - 1][currroom - 1][entitycount - 1] = ENT_NONE;

    entitycount--;


    return true;
}


bool handleUseCommand(char itemsymbol, int currfloor, int currromm, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, bool objective[NUM_OBJECTIVES]) {

    // location checks
    if(currfloor < 1 || currromm < 1 || currromm > ROOMS_PER_FLOOR || currfloor > NUM_FLOORS) {

        cout << "Invalid location" << endl;
        return false;
    }

    // using item which don't have
    bool ishasitem = hasItem(inventory, inventorycount, itemsymbol);
    if(!ishasitem) {

        cout << "You don't have that item to use it" << endl;
        return false;
    }

    bool used = false;
    switch(itemsymbol) {
        case ENT_FUSE: {
            // checking for room panel
            if(currromm != 4 || currfloor != 3) {
                cout << "There is not control panel, take fuse to F3-R4" << endl;
                break;
            }

            // check for fuse for installing
            bool caninstallfuse = installFuseControlPanel(inventory, inventorycount, objective, score);
            if(!caninstallfuse) {
                cout << "The fuse cannot be installed " << endl;
                break;
            }

            cout << "fuse installed at control panel ( +" << SCORE_INSTALL_FUSE << " points)" << endl;

            // is lift 2 fuctional
            if(objective[OBJ_LIFT2_ACTIVE]) {
                cout << "lift 2 is now functionnal " << endl;
            } else {
                cout << "collect lift pass to active the life " << endl;
            }

            used = true;
            break;
        }

        case ENT_CAT_CARRIER: {
            // checking for cat
            if(currfloor != 3 || currromm != 3) {
                cout << "in this room there is no cat , cat is in F3-R3" << endl;
                break;
            }

            // removing the cart carrier
            removeItem(inventory, inventorycount, ENT_CAT_CARRIER);

            // marking completetion status
            objective[OBJ_CAT_SECURED] = true;

            // changing score
            applyScoreDelta(score, SCORE_SECURE_CAT);

            cout << "secured the cat in the carrier (+" << SCORE_SECURE_CAT << " points)" << endl;
            used = true;
            break;
        }

        case ENT_CABINET_TRAIN_KEY: {
            // checking for location
            if(currfloor != 5 || currromm != 2) {
                cout << "use training key at train boarding platform F5-R2" << endl;
                break;
            }

            // can not leave without securing cat and resucueing passenger
            if(!objective[OBJ_PASSENGER_RESCUED] || !objective[OBJ_CAT_SECURED]) {
                cout << "can not leave without rescuing passenger and securing cat" << endl;
                break;
            }

            // setting completetion status
            objective[OBJ_TRAIN_PREPARED] = true;

            // score changing
            applyScoreDelta(score, SCORE_PREPARE_TRAIN);

            // setting mission completion
            objective[OBJ_MISSION_WON] = true;

            // chaging score
            applyScoreDelta(score, SCORE_MISSION_VICTORY);

            cout << "MISSION Successfully complete" << endl;

            used = true;
            break;
        }

        case ENT_MEDICAL_KIT: {
            // checking for location
            if(currfloor != 4 || currromm != 1) {
                cout << "there is not injured passenge he is in F4-R1" << endl;
                break;
            }

            // removing medical kit
            removeItem(inventory, inventorycount, ENT_MEDICAL_KIT);

            // marking completetion status
            objective[OBJ_PASSENGER_RESCUED] = true;

            // changing score
            applyScoreDelta(score, SCORE_RESCUE_PASSENGER);

            cout << "You have been treated the injured passenger (+" << SCORE_RESCUE_PASSENGER << " points )" << endl;

            used = true;
            break;
        }
        default:
            cout << "cannot use this item in this way " << endl;
    }

    if(used) {
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
    }

    return used;
}

bool handleUnlockCabinetCommand(const char* code, int currfloor, int currroom, bool objective[NUM_OBJECTIVES], int& score, char roomentites[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entitycount) {

    // checking for incorrect locatin
    if(currfloor < 1 || currroom < 1 || currfloor > NUM_FLOORS || currroom > ROOMS_PER_FLOOR || entitycount < 0 || entitycount > MAX_ENTITIES_PER_ROOM) {

        cout << "Location is not vaild" << endl;
        return false;
    }


    // checking location of cabinet
    if(currroom != 1 || currfloor != 5) {
        cout << "cabinet is not here check it in F5-R1" << endl;
        return false;
    }

    // is already unloacked
    if(objective[OBJ_CABINET_UNLOCKED]) {
        cout << "cabinet is unlocked already" << endl;
        return false;
    }

    // is cabinet is this room
    bool cabinetfound = false;
    for(int i = 0; i < entitycount; i++) {

        if(roomentites[currfloor - 1][currroom - 1][i] == ENT_CABINET_TRAIN_KEY) {
            cabinetfound = true;
            break;
        }
    }

    if(!cabinetfound) {
        cout << "there is not cabinet in the room" << endl;
        return false;
    }

    // is correct code entered
    if(!verifyCabinetCode(code, objective)) {

        if(!objective[OBJ_CLUE_2] || !objective[OBJ_CLUE_4] || !objective[OBJ_CLUE_7]) {
            cout << "you don't found all clue digit till now" << endl;
        } else {
            cout << "code is not correct , can't open cabinet" << endl;
        }

        return false;
    }

    // mark completion status
    objective[OBJ_CABINET_UNLOCKED] = true;

    // updating score
    applyScoreDelta(score, SCORE_CABINET_UNLOCK);

    cout << "cabinet is now unlocked (+" << SCORE_CABINET_UNLOCK << " points ) , train key is inside it you can collect it" << endl;
    return true;

}


void runSimulation(int& playerfloor, int& playerroom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, bool objective[NUM_OBJECTIVES], int& emergencytripsleft, char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entitycount[NUM_FLOORS][ROOMS_PER_FLOOR]) {

    char line[MAX_LINE_LEN];
    char command[32];
    bool quiterequeste = false;
    bool showroom = true;

    // sselecting starting room
    bool startchoose = false;
    while(!startchoose) {
        cout << "\nEnter your starting location (Floor Room): ";

        if(!cin.getline(line, MAX_LINE_LEN)) {

            if(cin.eof()) { // empty input
                cout << "YOu entered nothing" << endl;
                return;
            }

            cin.clear(); // clearing input buffer
            cin.ignore(1000, '\n');
            line[0] = '\0';
        }

        int startfloor = 0, startroom = 0;
        char extra;

        // validating room and floor and is there any extra char in input or not
        istringstream input(line);
        if((input >> startfloor >> startroom) && !(input >> extra) && validateStartingRoom(startfloor, startroom, horizontalconn)) {

            playerfloor = startfloor;
            playerroom = startroom;
            startchoose = true;
        } else {
            cout << "you enter invalid room or floor , floor are 1 to 5 and room are 1 to 4" << endl;
        }
    }

    cout << "for seeing commads type 'help' " << endl;

    while(!quiterequeste && !checkEndConditions(energy, time, objective)) {

        renderDashboard(playerfloor, playerroom, energy, time, score, inventory, inventorycount, emergencytripsleft);

        // rendering room details
        if(showroom) {
            renderRoomDetails(playerfloor, playerroom, roomentities, entitycount[playerfloor - 1][playerroom - 1]);
            showroom = false;
        }

        cout << "\nCommand: ";

        // ???
        if(!cin.getline(line, MAX_LINE_LEN)) {

            if(cin.eof()) {
                break; // end of inputing
            }
            cin.clear();
            cin.ignore(1000, '\n');
            line[0] = '\0';
        }

        istringstream input(line);
        if(!(input >> setw(32 - 1) >> command))
            continue; // blank line

        int& roomcount = entitycount[playerfloor - 1][playerroom - 1];

        if(stringEquals(command, "move")) {
        // move commad
            int floor = 0, room = 0;

            istringstream input(line);
            string command;

            if(input >> command >> floor >> room) {

                // ???
                if(handleMoveCommand(floor, room, playerfloor, playerroom, energy, time, horizontalconn, inventory, inventorycount, emergencytripsleft, objective[OBJ_LIFT2_ACTIVE])) {
                    showroom = true;
                }
            } else {
                cout << "move floor room such as 'move 5 4' " << endl;
            }

        } else if(stringEquals(command, "inspect")) {
            // inspect command

            handleInspectCommand(playerfloor, playerroom, energy, time, roomentities, roomcount, objective, score);

        } else if(stringEquals(command, "collect")) {
            // collect command

            istringstream input(line);
            string command;
            char item;

            if(input >> command >> item) {

                bool iscollected = handleCollectCommand(item, playerfloor, playerroom, energy, time, score, roomentities, roomcount, inventory, inventorycount, objective);

                if(iscollected && item == ENT_EMERGENCY_CARD) {

                    emergencytripsleft = EMERGENCY_TRIPS_GRANTED;
                    cout << "card grant " << EMERGENCY_TRIPS_GRANTED << " emergency trips on life 2" << endl;

                }

                if(iscollected)
                    showroom = true;

            } else {
                cout << "use collect symbol such as collect < " << endl;
            }

        } else if(stringEquals(command, "use")) {
            // use command
            char item = ' ';
            string command;
            istringstream input(line);

            if(input >> command >> item) {

                handleUseCommand(item, playerfloor, playerroom, energy, time, score, inventory, inventorycount, objective);

            } else {
                cout << "input : use symbol such as use %" << endl;
            }

        }
         else if(stringEquals(command, "code")) {
            // code commad

            string code;
            string command;

            istringstream input(line);

            if(input >> command >> code) {

                if(handleUnlockCabinetCommand(code.c_str(), playerfloor, playerroom, objective, score, roomentities, roomcount)) {

                    applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                }

            } else {
                cout << "input : code digits such as code 427" << endl;
            }

        } else if(stringEquals(command, "look")) {
            // look commad
            renderRoomDetails(playerfloor, playerroom, roomentities, roomcount);

        } 
         else if(stringEquals(command, "map")) {
            // map commad
            renderAsciiBuilding(playerfloor, playerroom);

        } else if(stringEquals(command, "goals")) {
            // goals coomand
            renderObjectivesChecklist(objective);

        } else if(stringEquals(command, "save")) {

            if(saveGameStateToFile("./out/savegame.txt", playerfloor, playerroom, energy, time, score, inventory, inventorycount, objective, emergencytripsleft, roomentities, entitycount)) {
                cout << "game saved " << endl;
            } else {
                cout << "con't save the game " << endl;
            }

        } else if(stringEquals(command, "load")) {

            if(loadGameStateFromFile("./out/savegame.txt", playerfloor, playerroom, energy, time, score, inventory, inventorycount, objective, emergencytripsleft, roomentities, entitycount)) {
                cout << "game loaded" << endl;
                showroom = true;
            } else {
                cout << "con't load saved game" << endl;
            }

        } else if(stringEquals(command, "quit")) {

            quiterequeste = true;

        } else if(stringEquals(command, "help")) {

            cout << "Commands:" << endl;
            cout << " move floor room --> go to a connected room such as move 3 2) " << endl;
            cout << " inspect --> search the room reveal clue digits " << endl;
            cout << " collect symbol --> pick up an item such as collect < " << endl;
            cout << " use symbol --> use an item you carry (example: use %)" << endl;
            cout << " code digits --> try a code on the cabinet such code 427 " << endl;
            cout << " look , map , goals --> show room items, building map, objectives" << endl;
            cout << " save | load --> save or resume the game " << endl;
            cout << " help | quit" << endl;

        } else {

            cout << "invaild command, type 'help' to see appropreate commands" << endl;
        }
    }

<<<<<<< HEAD
    bool iswon = objective[OBJ_MISSION_WON] ; 
    bool isfailed = !iswon && (energy <= 0 || time <= 0) ; 
    if(isfailed) {
        objective[OBJ_MISSION_FAILED] = true ; 
=======
    bool iswon = objective[OBJ_MISSION_WON];
    if(!iswon) {
        objective[OBJ_MISSION_FAILED] = true;
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582
    }

    cout << endl << endl << endl;
    if(iswon) {
        cout << "mission completed " << endl;
    } else if(energy <= 0) {
        cout << "mission failed : you ran out of energy" << endl;
    } else if(time <= 0) {
        cout << "mission failed : you ran out of time" << endl;
    } else {
<<<<<<< HEAD
        cout << "mission abandoned" << endl ; 
    } 

    cout << "final score : " << score << endl ; 
    cout << endl  ; 

    // summary is written only when game ends not for quite
    if(iswon || isfailed) {
        writeGameSummaryReport("./out/game_summary.txt" , score , energy , time , objective , iswon)  ; 
    } else {
        cout << "game abandoned , summary file not written" << endl ; 
    }
    
}
=======
        cout << "mission abandoned" << endl;
    }
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582

    cout << "final score : " << score << endl;
    cout << endl;

    writeGameSummaryReport("./out/game_summary.txt", score, energy, time, objective, iswon);
}