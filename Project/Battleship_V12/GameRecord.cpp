#include "GameRecord.h"
#include <cstring>

GameRecord::GameRecord()
    : difficulty{}, winner{}
{
    rounds = 0;
    playerShots = 0;
    playerHits = 0;
    computerShots = 0;
    computerHits = 0;
}

GameRecord::GameRecord(const std::string &level,
                       const std::string &winningPlayer,
                       int roundCount, int pShots, int pHits,
                       int cShots, int cHits)
    : difficulty{}, winner{}
{
    setDifficulty(level);
    setWinner(winningPlayer);

    rounds = roundCount;
    playerShots = pShots;
    playerHits = pHits;
    computerShots = cShots;
    computerHits = cHits;
}

void GameRecord::setDifficulty(const std::string &name)
{
    std::strncpy(difficulty, name.c_str(), sizeof(difficulty) - 1);
    difficulty[sizeof(difficulty) - 1] = '\0';
}

void GameRecord::setWinner(const std::string &name)
{
    std::strncpy(winner, name.c_str(), sizeof(winner) - 1);
    winner[sizeof(winner) - 1] = '\0';
}

bool GameRecord::read(std::istream &in)
{
    if (!in.read(reinterpret_cast<char *>(this), sizeof(*this)))
    {
        return false;
    }

    difficulty[sizeof(difficulty) - 1] = '\0';
    winner[sizeof(winner) - 1] = '\0';

    return true;
}

void GameRecord::write(std::ostream &out) const
{
    out.write(reinterpret_cast<const char *>(this), sizeof(*this));
}
