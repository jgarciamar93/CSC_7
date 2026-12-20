#include "ComputerAI.h"
#include <cstdlib>
#include <stdexcept>
using namespace std;

const char WATER = '~';
const char HIT = 'X';

const int ComputerAI::SIZE;

ComputerAI::ComputerAI()
{
    reset();
}

ComputerAI::~ComputerAI()
{
}

void ComputerAI::reset()
{
    guesses.fill(WATER);
}

char ComputerAI::getGuess(int row, int col) const
{
    return guesses.at(row, col);
}

void ComputerAI::setGuess(int row, int col, char result)
{
    guesses.at(row, col) = result;
}

void ComputerAI::randomAttack(int &row, int &col) const
{
    if (!guesses.contains(WATER))
    {
        throw std::runtime_error("No untried computer attack positions remain.");
    }

    do
    {
        row = rand() % SIZE;
        col = rand() % SIZE;

    } while (getGuess(row, col) != WATER);
}

bool ComputerAI::targetAttack(int &row, int &col, bool hard) const
{
    row = -1;
    col = -1;

    // Hard mode first tries to extend a line of hits.
    if (hard)
    {
        for (int r = 0; r < SIZE && row == -1; r++)
        {
            for (int c = 0; c < SIZE && row == -1; c++)
            {
                if (getGuess(r, c) != HIT)
                {
                    continue;
                }

                int dr[4] = {-1, 1, 0, 0};
                int dc[4] = {0, 0, -1, 1};

                for (int i = 0; i < 4 && row == -1; i++)
                {
                    int nr = r + dr[i];
                    int nc = c + dc[i];
                    int backR = r - dr[i];
                    int backC = c - dc[i];

                    if (nr >= 0 && nr < SIZE &&
                        nc >= 0 && nc < SIZE &&
                        backR >= 0 && backR < SIZE &&
                        backC >= 0 && backC < SIZE &&
                        getGuess(nr, nc) == WATER &&
                        getGuess(backR, backC) == HIT)
                    {
                        row = nr;
                        col = nc;
                    }
                }
            }
        }
    }

    // Search around unfinished hits.
    for (int r = 0; r < SIZE && row == -1; r++)
    {
        for (int c = 0; c < SIZE && row == -1; c++)
        {
            if (getGuess(r, c) != HIT)
            {
                continue;
            }

            int nextRow[4] = {r - 1, r + 1, r, r};
            int nextCol[4] = {c, c, c - 1, c + 1};

            for (int i = 0; i < 4 && row == -1; i++)
            {
                int nr = nextRow[i];
                int nc = nextCol[i];

                if (nr >= 0 && nr < SIZE &&
                    nc >= 0 && nc < SIZE &&
                    getGuess(nr, nc) == WATER)
                {
                    row = nr;
                    col = nc;
                }
            }
        }
    }

    return row != -1;
}

