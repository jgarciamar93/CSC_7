#include "ShipInfo.h"

ShipInfo::ShipInfo()
{
    name = "";
    size = 0;
    hits = 0;
}

ShipInfo::ShipInfo(const std::string &shipName, int shipSize)
{
    name = shipName;
    size = shipSize;
    hits = 0;
}

ShipInfo::~ShipInfo()
{
}

void ShipInfo::addHit()
{
    if (hits < size)
    {
        hits++;
    }
}

bool ShipInfo::isSunk() const
{
    return hits == size;
}
