
#include "logger.h"
#include <fstream>
using namespace std;

bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    if (playerFloor < 1 || playerFloor > NUM_FLOORS ||
        playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR ||
        energy < 0 || energy > MAX_ENERGY ||
        time < 0 || time > MAX_TIME ||
        score < 0 ||
        inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY ||
        emergencyTripsLeft < 0 || emergencyTripsLeft > 3)
    {
        return false;
    }

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            if (entityCounts[f][r] < 0 || entityCounts[f][r] > MAX_ENTITIES_PER_ROOM)
            {
                return false;
            }
        }
    }

    ofstream file(filename);

    if (!file)
    {
        return false;
    }

    file << playerFloor << '\n';
    file << playerRoom << '\n';
    file << energy << '\n';
    file << time << '\n';
    file << score << '\n';
    file << inventoryCount << '\n';

    for (int i = 0; i < inventoryCount; i++)
    {
        file << static_cast<int>(static_cast<unsigned char>(inventory[i])) << '\n';
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        file << (objectives[i] ? 1 : 0) << '\n';
    }

    file << emergencyTripsLeft << '\n';

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            file << entityCounts[f][r] << '\n';

            for (int e = 0; e < entityCounts[f][r]; e++)
            {
                file << static_cast<int>(
                    static_cast<unsigned char>(roomEntities[f][r][e])) << '\n';
            }
        }
    }

    file.close();

    return !file.fail();
}

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ifstream file(filename);

    if (!file)
    {
        return false;
    }

    int newFloor, newRoom, newEnergy, newTime, newScore;
    int newInventoryCount, newEmergencyTrips;

    char newInventory[MAX_INVENTORY_CAPACITY];
    bool newObjectives[NUM_OBJECTIVES];
    char newRoomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int newEntityCounts[NUM_FLOORS][ROOMS_PER_FLOOR];

    if (!(file >> newFloor >> newRoom >> newEnergy >> newTime
               >> newScore >> newInventoryCount))
    {
        return false;
    }

    if (newFloor < 1 || newFloor > NUM_FLOORS ||
        newRoom < 1 || newRoom > ROOMS_PER_FLOOR ||
        newEnergy < 0 || newEnergy > MAX_ENERGY ||
        newTime < 0 || newTime > MAX_TIME ||
        newScore < 0 ||
        newInventoryCount < 0 || newInventoryCount > MAX_INVENTORY_CAPACITY)
    {
        return false;
    }

    for (int i = 0; i < newInventoryCount; i++)
    {
        int symbol;

        if (!(file >> symbol) || symbol < 0 || symbol > 255)
        {
            return false;
        }

        newInventory[i] = static_cast<char>(symbol);
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        int value;

        if (!(file >> value) || (value != 0 && value != 1))
        {
            return false;
        }

        newObjectives[i] = (value == 1);
    }

    if (!(file >> newEmergencyTrips) ||
        newEmergencyTrips < 0 || newEmergencyTrips > 3)
    {
        return false;
    }

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            if (!(file >> newEntityCounts[f][r]) ||
                newEntityCounts[f][r] < 0 ||
                newEntityCounts[f][r] > MAX_ENTITIES_PER_ROOM)
            {
                return false;
            }

            for (int e = 0; e < newEntityCounts[f][r]; e++)
            {
                int symbol;

                if (!(file >> symbol) || symbol < 0 || symbol > 255)
                {
                    return false;
                }

                newRoomEntities[f][r][e] = static_cast<char>(symbol);
            }
        }
    }

    playerFloor = newFloor;
    playerRoom = newRoom;
    energy = newEnergy;
    time = newTime;
    score = newScore;
    inventoryCount = newInventoryCount;
    emergencyTripsLeft = newEmergencyTrips;

    for (int i = 0; i < inventoryCount; i++)
    {
        inventory[i] = newInventory[i];
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        objectives[i] = newObjectives[i];
    }

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            entityCounts[f][r] = newEntityCounts[f][r];

            for (int e = 0; e < entityCounts[f][r]; e++)
            {
                roomEntities[f][r][e] = newRoomEntities[f][r][e];
            }
        }
    }

    return true;
}

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
{
    ofstream file(filename);

    if (!file)
    {
        return;
    }

    const char* objectiveNames[NUM_OBJECTIVES] =
    {
        "Master Key Collected",
        "Clue Digit 4 Found",
        "Clue Digit 2 Found",
        "Clue Digit 7 Found",
        "Cabinet Unlocked",
        "Train Key Acquired",
        "Fuse Collected",
        "Fuse Installed",
        "Lift Pass Collected",
        "Lift 2 Activated",
        "Passenger Rescued",
        "Cat Carrier Collected",
        "Cat Secured",
        "Train Prepared",
        "Mission Won",
        "Mission Failed"
    };

    file << "========== THE LAST TRAIN ==========\n";
    file << "FINAL GAME SUMMARY\n\n";

    file << "Game Result: ";

    if (victory)
    {
        file << "VICTORY\n";
    }
    else
    {
        file << "DEFEAT\n";
    }

    file << "Final Score: " << score << '\n';
    file << "Remaining Energy: " << remainingEnergy << '\n';
    file << "Remaining Time: " << remainingTime << '\n';

    file << "\n--- OBJECTIVE CHECKLIST ---\n";

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        file << objectiveNames[i] << ": ";

        if (objectives[i])
        {
            file << "Completed\n";
        }
        else
        {
            file << "Not Completed\n";
        }
    }

    file << "\n --- END OF REPORT --- \n";

    file.close();
}


