#include "level.h"
#include "util.h"
#include<iostream>
#include<fstream>
#include<cstring>
#include<string>
using namespace std;

bool loadBuildingMap(const char* filename, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ifstream file(filename);

    if(!file)
        return false;

    for(int f = 0; f < NUM_FLOORS; f++)
    {
        for(int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            entityCounts[f][r] = 0;

            for(int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
                roomEntities[f][r][e] = ENT_NONE;
        }

        for(int c = 0; c < ROOMS_PER_FLOOR - 1; c++)
            horizontalConn[f][c] = CONN_NONE;
    }

    string line;
    bool floorfound[NUM_FLOORS] = {false};

    while(getline(file, line))
    {
        if(line.find("-R1") != string::npos)
        {
            int pos = line.find("F");

            if(pos == string::npos || pos + 1 >= line.length())
                return false;

            int floor = line[pos + 1] - '0';

            if(floor < 1 || floor > NUM_FLOORS || floorfound[floor - 1])
                return false;

            if(line.length() < 56)
                return false;

            floorfound[floor - 1] = true;

            horizontalConn[floor - 1][0] = line[20];

            if(line[31] == 'L' && line[32] == '1')
                horizontalConn[floor - 1][1] = '1';
            else
                horizontalConn[floor - 1][1] = line[32];

            horizontalConn[floor - 1][2] = line[44];

            string entityLine;

            if(!getline(file, entityLine))
                return false;

            if(entityLine.length() < 56)
                return false;

            for(int r = 0; r < ROOMS_PER_FLOOR; r++)
            {
                int start = 9 + r * 12;
                int end = start + 10;

                for(int i = start; i <= end; i++)
                {
                    char symbol = entityLine[i];
                    bool validEntity = false;

                    switch(symbol)
                    {
                        case ENT_MASTER_KEY:
                        case ENT_ENERGY_PACK:
                        case ENT_EMERGENCY_TOOLKIT:
                        case ENT_CLUE_4:
                        case ENT_FUSE:
                        case ENT_CAT:
                        case ENT_CONTROL_PANEL:
                        case ENT_LIFT_PASS:
                        case ENT_PASSENGER:
                        case ENT_MEDICAL_KIT:
                        case ENT_EMERGENCY_CARD:
                        case ENT_CLUE_2:
                        case ENT_CLUE_7:
                        case ENT_CABINET_TRAIN_KEY:
                        case ENT_CAT_CARRIER:
                        case ENT_OBSERVATION_TOKEN:
                            validEntity = true;
                            break;
                    }

                    if(validEntity)
                    {
                        if(entityCounts[floor - 1][r] >= MAX_ENTITIES_PER_ROOM)
                            return false;

                        roomEntities[floor - 1][r][entityCounts[floor - 1][r]] = symbol;
                        entityCounts[floor - 1][r]++;
                    }
                }
            }
        }
    }

    for(int f = 0; f < NUM_FLOORS; f++)
        if(floorfound[f] == false)
            return false;

    return true;
}


bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
{
    ifstream file(filename);

    if(!file)
        return false;

    string key;
    string value;

    bool foundStatus = false;
    bool foundStartRoom = false;
    bool foundPassenger = false;
    bool foundCat = false;
    bool foundClues = false;
    bool foundCabinet = false;
    bool foundTrainKey = false;
    bool foundFuse = false;
    bool foundLiftPass = false;
    bool foundTrainPrepared = false;
    bool foundAtTrain = false;

    int tempFloor = playerFloor;
    int tempRoom = playerRoom;
    int tempEnergy = energy;
    int tempTime = time;
    int tempScore = score;
    int tempEmergencyTrips = emergencyTripsLeft;
    int tempInventoryCount = 0;

    char tempInventory[MAX_INVENTORY_CAPACITY];
    bool tempObjectives[NUM_OBJECTIVES] = {false};

    while(file >> key)
    {
        if(key == "GAME_STATUS:")
        {
            file >> value;
            if(value != "NOT_STARTED")
                return false;
            foundStatus = true;
        }

        else if(key == "START_ROOM:")
        {
            file >> value;

            if(value != "PLAYER_SELECTS")
                return false;

            foundStartRoom = true;
        }

        else if(key == "PASSENGER_RESCUED:")
        {
            file >> value;

            if(value != "NO")
                return false;

            foundPassenger = true;
        }

        else if(key == "CAT_RESCUED:")
        {
            file >> value;

            if(value != "NO")
                return false;

            foundCat = true;
        }

        else if(key == "CLUES_COLLECTED:")
        {
            file >> value;

            if(value != "NONE")
                return false;

            foundClues = true;
        }

        else if(key == "CABINET_OPENED:")
        {
            file >> value;

            if(value != "NO")
                return false;

            foundCabinet = true;
        }

        else if(key == "TRAIN_KEY_FOUND:")
        {
            file >> value;

            if(value != "NO")
                return false;

            foundTrainKey = true;
        }

        else if(key == "FUSE_INSTALLED:")
        {
            file >> value;

            if(value != "NO")
                return false;

            foundFuse = true;
        }

        else if(key == "LIFT_PASS_FOUND:")
        {
            file >> value;

            if(value != "NO")
                return false;

            foundLiftPass = true;
        }

        else if(key == "TRAIN_PREPARED:")
        {
            file >> value;

            if(value != "NO")
                return false;

            foundTrainPrepared = true;
        }

        else if(key == "AT_TRAIN:")
        {
            file >> value;

            if(value != "NO")
                return false;

            foundAtTrain = true;
        }

        else
            return false;
    }

    if(!foundStatus || !foundStartRoom || !foundPassenger || !foundCat ||
       !foundClues || !foundCabinet || !foundTrainKey || !foundFuse ||
       !foundLiftPass || !foundTrainPrepared || !foundAtTrain)
        return false;

    if(tempFloor < 1 || tempFloor > NUM_FLOORS ||
       tempRoom < 1 || tempRoom > ROOMS_PER_FLOOR)
        return false;

    if(tempEnergy < 0 || tempEnergy > MAX_ENERGY ||
       tempTime < 0 || tempTime > MAX_TIME || tempScore < 0)
        return false;

    playerFloor = tempFloor;
    playerRoom = tempRoom;
    energy = tempEnergy;
    time = tempTime;
    score = tempScore;
    emergencyTripsLeft = tempEmergencyTrips;
    inventoryCount = tempInventoryCount;

    for(int i = 0; i < tempInventoryCount; i++)
        inventory[i] = tempInventory[i];

    for(int i = 0; i < NUM_OBJECTIVES; i++)
        objectives[i] = tempObjectives[i];

    return true;
}


bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
    if(startFloor < 1 || startFloor > NUM_FLOORS)
        return false;

    if(startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
        return false;

    return true;
}


const char* getEntityName(char entitySymbol)
{
    switch(entitySymbol)
    {
        case ENT_MASTER_KEY: return "Master Key";
        case ENT_ENERGY_PACK: return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT: return "Emergency Toolkit";
        case ENT_CLUE_4: return "Clue Digit 4";
        case ENT_FUSE: return "Fuse";
        case ENT_CAT: return "Cat";
        case ENT_CONTROL_PANEL: return "Control Panel";
        case ENT_LIFT_PASS: return "Lift Pass";
        case ENT_PASSENGER: return "Passenger";
        case ENT_MEDICAL_KIT: return "Medical Kit";
        case ENT_EMERGENCY_CARD: return "Emergency Card";
        case ENT_CLUE_2: return "Clue Digit 2";
        case ENT_CLUE_7: return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY: return "Cabinet Train Key";
        case ENT_CAT_CARRIER: return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN: return "Observation Token";
        default: return "Unknown Entity";
    }
}

