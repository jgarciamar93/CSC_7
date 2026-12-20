#ifndef HARDAI_H
#define HARDAI_H

#include "ComputerAI.h"

class HardAI : public ComputerAI
{
private:
    struct Position
    {
        int row;
        int col;
    };

public:
    void chooseAttack(int &row, int &col) const override;
};

#endif
