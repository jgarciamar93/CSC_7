#ifndef COMPUTERAI_H
#define COMPUTERAI_H

#include "GameBoard.h"

class ComputerAI
{
protected:
    static const int SIZE = GameBoard::getBoardSize();

    void randomAttack(int &row, int &col) const;
    bool targetAttack(int &row, int &col, bool hard) const;

private:
    Grid<char, SIZE> guesses;

public:
    ComputerAI();
    virtual ~ComputerAI();

    void reset();
    char getGuess(int row, int col) const;
    void setGuess(int row, int col, char result);

    virtual void chooseAttack(int &row, int &col) const = 0;
};

#endif
