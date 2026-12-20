#ifndef MEDIUMAI_H
#define MEDIUMAI_H

#include "ComputerAI.h"

class MediumAI : public ComputerAI
{
public:
    void chooseAttack(int &row, int &col) const override;
};

#endif
