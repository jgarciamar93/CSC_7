#include "MediumAI.h"

void MediumAI::chooseAttack(int &row, int &col) const
{
    if (!targetAttack(row, col, false))
    {
        randomAttack(row, col);
    }
}
