
#include "simulator.h"
#include "switches.h"
#include "physics.h"
#include "viewer_iface.h"
#include "logger.h"
#include "level.h"
#include "util.h"
#include <iostream>
#include <cstring>
#include <limits>
#include <cctype>
using namespace std;
bool readIntInput(const char* prompt, int& value)
{
    cout << prompt;
    if(cin >> value)
        return true;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input. Please enter a number." << endl;
    return false;
}
bool readCharInput(const char* prompt, char& value)
{
    cout << prompt;
    if(cin >> value)
        return true;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input." << endl;
    return false;
}
bool readCodeInput(const char* prompt, char code[16])
{
    cout << prompt;
    cin.width(16);
    if(!(cin >> code))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid cabinet code input." << endl;
        return false;
    }
    int nextChar = cin.peek();
    if(nextChar != EOF && !isspace((unsigned char)nextChar))
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Code is too long." << endl;
        return false;
    }
    return true;
}
void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    bool running = true;
    int choice;
    while(running)
    {
        printHeader("THE LAST TRAIN");
        renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
        renderAsciiBuilding(playerFloor, playerRoom);
        renderRoomDetails(playerFloor, playerRoom, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]);
        renderObjectivesChecklist(objectives);
        cout << endl;
        cout << "1. Move" << endl;
        cout << "2. Inspect Room" << endl;
        cout << "3. Collect Item" << endl;
        cout << "4. Use Item" << endl;
        cout << "5. Unlock Cabinet" << endl;
        cout << "6. Save Game" << endl;
        cout << "7. Load Game" << endl;
        cout << "8. Exit Game" << endl;
        if(!readIntInput("Enter your choice: ", choice))
            continue;
        if(choice == 1)
        {
            int targetFloor, targetRoom;
            if(!readIntInput("Enter target floor: ", targetFloor))
                continue;
            if(!readIntInput("Enter target room: ", targetRoom))
                continue;
            handleMoveCommand(targetFloor, targetRoom, playerFloor, playerRoom,
                              energy, time, horizontalConn, inventory, inventoryCount,
                              emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);
        }
        else if(choice == 2)
        {
            handleInspectCommand(playerFloor, playerRoom, energy, time,
                                 roomEntities,
                                 entityCounts[playerFloor - 1][playerRoom - 1],
                                 objectives, score);
        }
        else if(choice == 3)
        {
            char itemSymbol;
            if(!readCharInput("Enter item symbol to collect: ", itemSymbol))
                continue;
            handleCollectCommand(itemSymbol, playerFloor, playerRoom,
                                 energy, time, score, roomEntities,
                                 entityCounts[playerFloor - 1][playerRoom - 1],
                                 inventory, inventoryCount, objectives);
        }
        else if(choice == 4)
        {
            char itemSymbol;
            if(!readCharInput("Enter item symbol to use: ", itemSymbol))
                continue;
            handleUseCommand(itemSymbol, playerFloor, playerRoom,
                             energy, time, score, inventory,
                             inventoryCount, objectives);
        }
        else if(choice == 5)
        {
            char code[16];
            if(!readCodeInput("Enter cabinet code: ", code))
                continue;
            handleUnlockCabinetCommand(code, playerFloor, playerRoom,
                                       energy, time, objectives, score,
                                       roomEntities,
                                       entityCounts[playerFloor - 1][playerRoom - 1]);
        }
        else if(choice == 6)
        {
            if(saveGameStateToFile("out/savegame.txt",
                                   playerFloor, playerRoom, energy, time, score,
                                   inventory, inventoryCount, objectives,
                                   emergencyTripsLeft, roomEntities, entityCounts))
                cout << "Game saved successfully." << endl;
            else
                cout << "Unable to save game." << endl;
        }
        else if(choice == 7)
        {
            if(loadGameStateFromFile("out/savegame.txt",
                                     playerFloor, playerRoom, energy, time, score,
                                     inventory, inventoryCount, objectives,
                                     emergencyTripsLeft, roomEntities, entityCounts))
                cout << "Game loaded successfully." << endl;
            else
                cout << "Unable to load game." << endl;
        }
        else if(choice == 8)
        {
            saveGameStateToFile("out/savegame.txt",
                                playerFloor, playerRoom, energy, time, score,
                                inventory, inventoryCount, objectives,
                                emergencyTripsLeft, roomEntities, entityCounts);
            running = false;
        }
        else
            cout << "Invalid choice." << endl;
        if(energy <= 0 || time <= 0)
        {
            objectives[OBJ_MISSION_FAILED] = true;
            objectives[OBJ_MISSION_WON] = false;
            running = false;
        }
        if(objectives[OBJ_MISSION_WON])
            running = false;
    }
    if(objectives[OBJ_MISSION_WON] || objectives[OBJ_MISSION_FAILED])
    {
        writeGameSummaryReport("out/game_summary.txt", score, energy, time,
                               objectives, objectives[OBJ_MISSION_WON]);
        if(objectives[OBJ_MISSION_WON])
            cout << "MISSION COMPLETED! YOU WON!" << endl;
        else
            cout << "MISSION FAILED!" << endl;
    }
}
bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
{
    if(targetFloor < 1 || targetFloor > NUM_FLOORS ||
       targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
        return false;
    if(targetFloor == currentFloor && targetRoom == currentRoom)
        return false;
    char connType = CONN_NONE;
    int costEnergy = COST_MOVE_ORDINARY_ENERGY;
    int costTime = COST_MOVE_ORDINARY_TIME;
    bool emergencyTrip = false;
    if(targetFloor == currentFloor)
    {
        if(!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom,
                                horizontalConn, connType))
            return false;
        if(!canTraverse(targetFloor, targetRoom, connType, inventory,
                        inventoryCount, emergencyTripsLeft, lift2Operational))
            return false;
        if(connType == CONN_WINDOW)
        {
            costEnergy = COST_MOVE_WINDOW_ENERGY;
            costTime = COST_MOVE_WINDOW_TIME;
        }
        else if(connType != CONN_DOOR && connType != CONN_LOCKED_DOOR)
            return false;
    }
    else
    {
        bool validStairs =
            (currentFloor == 1 && currentRoom == 1 && targetFloor == 2 && targetRoom == 1) ||
            (currentFloor == 2 && currentRoom == 1 && targetFloor == 1 && targetRoom == 1) ||
            (currentFloor == 2 && currentRoom == 1 && targetFloor == 3 && targetRoom == 1) ||
            (currentFloor == 3 && currentRoom == 1 && targetFloor == 2 && targetRoom == 1) ||
            (currentFloor == 4 && currentRoom == 1 && targetFloor == 5 && targetRoom == 1) ||
            (currentFloor == 5 && currentRoom == 1 && targetFloor == 4 && targetRoom == 1);
        bool validLift1 = canUseLift1(currentFloor, targetFloor) &&
                          currentRoom == targetRoom &&
                          (currentRoom == 2 || currentRoom == 3);
        bool validLift2 = currentRoom == 4 && targetRoom == 4 &&
                          canUseLift2(currentFloor, targetFloor,
                                      lift2Operational, emergencyTripsLeft);
        if(validStairs)
            connType = 'S';
        else if(validLift1)
            connType = '1';
        else if(validLift2)
        {
            connType = '2';
            if(!lift2Operational)
                emergencyTrip = true;
        }
        else
            return false;
        if(!canTraverse(targetFloor, targetRoom, connType, inventory,
                        inventoryCount, emergencyTripsLeft, lift2Operational))
            return false;
        if(connType == '1' || connType == '2')
        {
            costEnergy = COST_MOVE_LIFT_ENERGY;
            costTime = COST_MOVE_LIFT_TIME;
        }
    }
    applyResourceDelta(energy, time, costEnergy, costTime);
    if(emergencyTrip)
        emergencyTripsLeft--;
    currentFloor = targetFloor;
    currentRoom = targetRoom;
    cout << "Movement successful." << endl;
    return true;
}
bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][NUM_ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
{
    if(currentFloor < 1 || currentFloor > NUM_FLOORS ||
       currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
        return false;
    if(entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM)
        return false;
    applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
    cout << "Inspecting room..." << endl;
    for(int i = 0; i < entityCount; i++)
    {
        char symbol = roomEntities[currentFloor - 1][currentRoom - 1][i];
        cout << getEntityName(symbol) << endl;
        if(symbol == ENT_CLUE_4 && !objectives[OBJ_CLUE_4])
        {
            objectives[OBJ_CLUE_4] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            cout << "Clue 4 discovered!" << endl;
        }
        else if(symbol == ENT_CLUE_2 && !objectives[OBJ_CLUE_2])
        {
            objectives[OBJ_CLUE_2] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            cout << "Clue 2 discovered!" << endl;
        }
        else if(symbol == ENT_CLUE_7 && !objectives[OBJ_CLUE_7])
        {
            objectives[OBJ_CLUE_7] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            cout << "Clue 7 discovered!" << endl;
        }
    }
    return true;
}
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES])
{
    if(currentFloor < 1 || currentFloor > NUM_FLOORS ||
       currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
        return false;
    if(entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM)
        return false;
    int index = -1;
    for(int i = 0; i < entityCount; i++)
    {
        if(roomEntities[currentFloor - 1][currentRoom - 1][i] == itemSymbol)
        {
            index = i;
            break;
        }
    }
    if(index == -1)
        return false;
    if(itemSymbol == ENT_CLUE_4 || itemSymbol == ENT_CLUE_2 ||
       itemSymbol == ENT_CLUE_7 || itemSymbol == ENT_CAT ||
       itemSymbol == ENT_PASSENGER || itemSymbol == ENT_CONTROL_PANEL)
        return false;
    if(itemSymbol == ENT_CABINET_TRAIN_KEY && !objectives[OBJ_CABINET_UNLOCKED])
        return false;
    bool goesInInventory =
        itemSymbol == ENT_MASTER_KEY ||
        itemSymbol == ENT_FUSE ||
        itemSymbol == ENT_LIFT_PASS ||
        itemSymbol == ENT_MEDICAL_KIT ||
        itemSymbol == ENT_EMERGENCY_CARD ||
        itemSymbol == ENT_CABINET_TRAIN_KEY ||
        itemSymbol == ENT_CAT_CARRIER;
    if(goesInInventory)
    {
        if(inventoryCount >= MAX_INVENTORY_CAPACITY)
            return false;
        if(hasItem(inventory, inventoryCount, itemSymbol))
            return false;
        if(!addItem(inventory, inventoryCount, itemSymbol))
            return false;
    }
    if(itemSymbol == ENT_MASTER_KEY)
    {
        objectives[OBJ_MASTER_KEY] = true;
        applyScoreDelta(score, SCORE_KEY_COLLECT);
    }
    else if(itemSymbol == ENT_FUSE)
        objectives[OBJ_FUSE_COLLECTED] = true;
    else if(itemSymbol == ENT_LIFT_PASS)
    {
        objectives[OBJ_LIFT_PASS] = true;
        applyScoreDelta(score, SCORE_LIFT_PASS);
    }
    else if(itemSymbol == ENT_CABINET_TRAIN_KEY)
    {
        objectives[OBJ_TRAIN_KEY] = true;
        applyScoreDelta(score, SCORE_TRAIN_KEY);
    }
    else if(itemSymbol == ENT_CAT_CARRIER)
        objectives[OBJ_CAT_CARRIER] = true;
    applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
    if(itemSymbol == ENT_ENERGY_PACK)
        applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
    else if(itemSymbol == ENT_EMERGENCY_TOOLKIT)
        applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
    else if(itemSymbol == ENT_OBSERVATION_TOKEN)
        applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
    for(int i = index; i < entityCount - 1; i++)
        roomEntities[currentFloor - 1][currentRoom - 1][i] =
        roomEntities[currentFloor - 1][currentRoom - 1][i + 1];
    entityCount--;
    roomEntities[currentFloor - 1][currentRoom - 1][entityCount] = ENT_NONE;
    cout << getEntityName(itemSymbol) << " collected successfully." << endl;
    return true;
}
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
{
    if(currentFloor < 1 || currentFloor > NUM_FLOORS ||
       currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
        return false;
    if(itemSymbol == ENT_CABINET_TRAIN_KEY)
    {
        if(currentFloor != 5 || currentRoom != 2)
            return false;
        if(!hasItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY))
            return false;
        if(!objectives[OBJ_PASSENGER_RESCUED] ||
           !objectives[OBJ_CAT_SECURED] ||
           !objectives[OBJ_LIFT2_ACTIVE] ||
           !objectives[OBJ_LIFT_PASS])
            return false;
        if(objectives[OBJ_TRAIN_PREPARED])
            return false;
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        if(energy <= 0 || time <= 0)
            return true;
        if(!removeItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY))
            return false;
        objectives[OBJ_TRAIN_PREPARED] = true;
        objectives[OBJ_MISSION_WON] = true;
        applyScoreDelta(score, SCORE_PREPARE_TRAIN);
        applyScoreDelta(score, SCORE_MISSION_VICTORY);
        return true;
    }
    else if(itemSymbol == ENT_FUSE)
    {
        if(currentFloor != 3 || currentRoom != 4)
            return false;
        if(!installFuseControlPanel(inventory, inventoryCount, objectives, score))
            return false;
    }
    else if(itemSymbol == ENT_CAT_CARRIER)
    {
        if(currentFloor != 3 || currentRoom != 3)
            return false;
        if(!objectives[OBJ_CAT_CARRIER] ||
           !hasItem(inventory, inventoryCount, ENT_CAT_CARRIER))
            return false;
        if(objectives[OBJ_CAT_SECURED])
            return false;
        if(!removeItem(inventory, inventoryCount, ENT_CAT_CARRIER))
            return false;
        objectives[OBJ_CAT_SECURED] = true;
        applyScoreDelta(score, SCORE_SECURE_CAT);
    }
    else if(itemSymbol == ENT_MEDICAL_KIT)
    {
        if(currentFloor != 4 || currentRoom != 1)
            return false;
        if(!hasItem(inventory, inventoryCount, ENT_MEDICAL_KIT))
            return false;
        if(objectives[OBJ_PASSENGER_RESCUED])
            return false;
        if(!removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT))
            return false;
        objectives[OBJ_PASSENGER_RESCUED] = true;
        applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
    }
    else
        return false;
    applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
    return true;
}
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                int& energy, int& time,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
{
    if(currentFloor != 5 || currentRoom != 1)
        return false;
    if(entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM)
        return false;
    if(objectives[OBJ_CABINET_UNLOCKED])
        return false;
    bool cabinetPresent = false;
    for(int i = 0; i < entityCount; i++)
    {
        if(roomEntities[currentFloor - 1][currentRoom - 1][i] == ENT_CABINET_TRAIN_KEY)
        {
            cabinetPresent = true;
            break;
        }
    }
    if(!cabinetPresent)
        return false;
    if(!verifyCabinetCode(code, objectives))
        return false;
    objectives[OBJ_CABINET_UNLOCKED] = true;
    applyScoreDelta(score, SCORE_CABINET_UNLOCK);
    applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
    cout << "Cabinet unlocked successfully!" << endl;
    return true;
}
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    if(energy <= 0 || time <= 0)
        return true;
    if(objectives[OBJ_MISSION_WON] || objectives[OBJ_MISSION_FAILED])
        return true;
    return false;
}
