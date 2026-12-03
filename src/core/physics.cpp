#include "physics.h"
#include "state.h"
#include "config.h"
#include "util.h"


using namespace std;

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType)
{
    outConnType = CONN_NONE;
    if (fromF < 1 || fromF > NUM_FLOORS || toF < 1 || toF > NUM_FLOORS || fromR < 1 || fromR > ROOMS_PER_FLOOR ||
        toR < 1 || toR > ROOMS_PER_FLOOR)
    {
        return false;
    }
    if (fromF != toF)
    {
        return false;
    }
    if (fromR - toR != 1 && toR - fromR != 1)
    {
        return false;
    }
    int roomIndex;
    if (fromR < toR)
    {
        roomIndex = fromR - 1;
    }
    else
    {
        roomIndex = toR - 1;
    }
    outConnType = horizontalConn[fromF - 1][roomIndex];
    if (outConnType == CONN_DOOR || outConnType == CONN_WINDOW || outConnType == CONN_LOCKED_DOOR)
    {
        return true;
    }
    return false;
}
  bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational)
{
    if (targetFloor < 1 || targetFloor > NUM_FLOORS || targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
    {
        return false;
    }

    if (connType == CONN_DOOR || connType == CONN_WINDOW)
    {
        return true;
    }

    if (connType == CONN_LOCKED_DOOR)
    {
        if (hasItem(inventory, inventoryCount, ENT_MASTER_KEY))
        {
            return true;
        }

        return false;
    }

    if (connType == 'S' || connType == '1')
    {
        return true;
    }
    if (connType == '2')
    {
        if (!((targetFloor == 2 || targetFloor == 4 || targetFloor == 5) && targetRoom == 4))
        {
            return false;
        }
        if (lift2Operational && hasItem(inventory, inventoryCount, ENT_LIFT_PASS))
        {
            return true;
        }

        if (!lift2Operational && emergencyTripsLeft > 0 && hasItem(inventory, inventoryCount, ENT_EMERGENCY_CARD))
        {
            return true;
        }

        return false;
    }
    return false;
}
void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
    energy = energy + deltaEnergy;
    time = time + deltaTime;

    energy = clampInt(energy, 0, MAX_ENERGY);
    time = clampInt(time, 0, MAX_TIME);
}
void applyScoreDelta(int& score, int deltaScore)
{
    score = score + deltaScore;
    if (score < 0)
    {
        score = 0;
    }
}
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol)
{
    if (inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
    {
        return false;
    }
    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == itemSymbol)
        {
            return true;
        }
    }
    return false;
}
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    if (inventoryCount < 0 || inventoryCount >= MAX_INVENTORY_CAPACITY)
    {
        return false;
    }
    if (itemSymbol == ENT_NONE)
    {
        return false;
    }
    inventory[inventoryCount] = itemSymbol;
    inventoryCount++;
    return true;
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    if (inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
    {
        return false;
    }
    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == itemSymbol)
        {
            for (int j = i; j < inventoryCount - 1; j++)
            {
                inventory[j] = inventory[j + 1];
            }
            inventoryCount--;
            inventory[inventoryCount] = ENT_NONE;

            return true;
        }
    }
    return false;
}

