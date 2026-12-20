#ifndef EASYAI_H
#define EASYAI_H

#include "ComputerAI.h"

class EasyAI : public ComputerAI
{
public:
    void chooseAttack(int &row, int &col) const override;
};

#endif
