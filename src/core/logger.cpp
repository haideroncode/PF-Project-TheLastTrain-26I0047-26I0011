#include "logger.h"
#include "util.h"
#include <iostream>
#include <fstream>
using namespace std;

// File persistence for savegame.txt and game_summary.txt using primitive variables
void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
{
    ofstream file;
    file.open(filename);
    if (!file.is_open())
    {
        cout << "Error: Could not open file.\n";
        return;
    }
    file << "THE LAST TRAIN - GAME SUMMARY" << endl;
    file << "Final Score: " << score << endl;
    file << "Remaining Energy: " << remainingEnergy << endl;
    file << "Remaining Time: " << remainingTime << endl;
    const char* objectiveNames[NUM_OBJECTIVES] =
    {
        "Master Key", "Clue 4", "Clue 2", "Clue 7",
        "Cabinet Unlocked", "Train Key", "Fuse Collected",
        "Fuse Installed", "Lift Pass", "Lift 2 Active",
        "Passenger Rescued", "Cat Carrier", "Cat Secured",
        "Train Prepared", "Mission Won", "Mission Failed"
    };
    file << "\nMISSION OBJECTIVES" << endl;
    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        if (objectives[i])
        {
            file << objectiveNames[i] << " [DONE]" << endl;
        }
        else
        {
            file << objectiveNames[i] << " [PENDING]" << endl;
        }
    }
    if (victory)
    {
        file << "\nRESULT: VICTORY" << endl;
    }
    else
    {
        file << "\nRESULT: FAILURE" << endl;
    }
    file.close();
}     