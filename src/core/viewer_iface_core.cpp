using namespace std;
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft)
{
    cout << "\n========== THE LAST TRAIN ==========\n";

    cout << "Player Location: Floor " << playerFloor << ", Room " << playerRoom << '\n';
    cout << "Energy: " << energy << "/" << MAX_ENERGY << '\n';
    cout << "Time: " << time << "/" << MAX_TIME << '\n';
    cout << "Score: " << score << '\n';
    cout << "Emergency Trips Left: " << emergencyTripsLeft << '\n';

    cout << "\nInventory: ";
    if (inventoryCount == 0)
    {
        cout << "Empty";
    }
    else
    {
        for (int i = 0; i < inventoryCount; i++)
        {
            cout << inventory[i] << " ";
        }
    }
    cout << "\n====================================\n";
}

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
{
    if (floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR)
    {
        cout << "Invalid room location.\n";
        return;
    }

    if (entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM)
    {
        cout << "Invalid entity count.\n";
        return;
    }
    cout << "\n--- ROOM DETAILS ---\n";
    cout << "Floor: " << floor << ", Room: " << room << '\n';

    if (entityCount == 0)
    {
        cout << "No entities remaining in this room.\n";
    }
    else
    {
        cout << "Entities in this room:\n";
        for (int i = 0; i < entityCount; i++)
        {
            cout << i + 1 << ". ";
            switch (roomEntities[floor - 1][room - 1][i])
            {
                case ENT_MASTER_KEY:
                    cout << "Master Key";
                    break;
                case ENT_ENERGY_PACK:
                    cout << "Energy Pack";
                    break;
                case ENT_EMERGENCY_TOOLKIT:
                    cout << "Emergency Toolkit";
                    break;
                case ENT_CLUE_4:
                    cout << "Clue Digit 4";
                    break;
                case ENT_FUSE:
                    cout << "Fuse";
                    break;
                case ENT_CAT:
                    cout << "Stranded Cat";
                    break;
                case ENT_CONTROL_PANEL:
                    cout << "Control Panel";
                    break;
                case ENT_LIFT_PASS:
                    cout << "Lift Pass";
                    break;
                case ENT_PASSENGER:
                    cout << "Stranded Passenger";
                    break;
                case ENT_MEDICAL_KIT:
                    cout << "Medical Kit";
                    break;
                case ENT_EMERGENCY_CARD:
                    cout << "Emergency Access Card";
                    break;
                case ENT_CLUE_2:
                    cout << "Clue Digit 2";
                    break;
                case ENT_CLUE_7:
                    cout << "Clue Digit 7";
                    break;
                case ENT_CABINET_TRAIN_KEY:
                    cout << "Cabinet / Train Key";
                    break;
                case ENT_CAT_CARRIER:
                    cout << "Cat Carrier";
                    break;
                case ENT_OBSERVATION_TOKEN:
                    cout << "Observation Token";
                    break;
                default:
                    cout << "Unknown Entity";
                    break;
            }
            cout << '\n';
        }
    }
    cout << "==================================\n";
}
void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    if (playerFloor < 1 || playerFloor > NUM_FLOORS ||
        playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR)
    {
        cout << "Invalid player location.\n";
        return;
    }
    cout << "\n========== BUILDING MAP ==========\n";
    for (int f = NUM_FLOORS; f >= 1; f--)
    {
        cout << "\nFloor " << f << ": ";

        for (int r = 1; r <= ROOMS_PER_FLOOR; r++)
        {
            if (f == playerFloor && r == playerRoom)
            {
                cout << "[ P ] ";
            }
            else
            {
                cout << "[ R" << r << " ] ";
            }
        }
        if (f == playerFloor)
        {
            cout << " <-- You are here";
        }
        cout << '\n';
    }
    cout << "\nP = Your current position\n";
    cout << "==================================\n";
}
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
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
    cout << "\n========== OBJECTIVES CHECKLIST ==========\n";
    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        cout << i + 1 << ". " << objectiveNames[i] << " : ";

        if (objectives[i])
        {
            cout << "[COMPLETED]";
        }
        else
        {
            cout << "[PENDING]";
        }

        cout << '\n';
    }
    cout << "==========================================\n";
}

