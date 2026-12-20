#ifndef GAMERECORD_H
#define GAMERECORD_H

#include <string>
#include <iostream>

class GameRecord
{
private:
    char difficulty[8];
    char winner[9];
    int rounds;
    int playerShots;
    int playerHits;
    int computerShots;
    int computerHits;

    void setDifficulty(const std::string &name);
    void setWinner(const std::string &name);

public:
    GameRecord();
    GameRecord(const std::string &level, const std::string &winningPlayer,
               int roundCount, int pShots, int pHits, int cShots, int cHits);

    const char *getDifficulty() const { return difficulty; }
    const char *getWinner() const { return winner; }
    int getRounds() const { return rounds; }
    int getPlayerShots() const { return playerShots; }
    int getPlayerHits() const { return playerHits; }
    int getComputerShots() const { return computerShots; }
    int getComputerHits() const { return computerHits; }

    bool read(std::istream &in);
    void write(std::ostream &out) const;
};

#endif
