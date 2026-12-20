#include "HardAI.h"
#include <cstdlib>
#include <vector>
using namespace std;

const char WATER = '~';

void HardAI::chooseAttack(int &row, int &col) const
{
    if (targetAttack(row, col, true))
    {
        return;
    }

    vector<Position> choices;

    // Checkerboard searching.
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if ((r + c) % 2 == 0 &&
                getGuess(r, c) == WATER)
            {
                Position position;
                position.row = r;
                position.col = c;
                choices.push_back(position);
            }
        }
    }

    if (!choices.empty())
    {
        int choice = rand() % choices.size();
        row = choices[choice].row;
        col = choices[choice].col;
    }
    else
    {
        randomAttack(row, col);
    }
}

