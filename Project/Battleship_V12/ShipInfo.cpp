#include "ShipInfo.h"
#include <iomanip>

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

ShipInfo::ShipInfo(const ShipInfo &other)
{
    name = other.name;
    size = other.size;
    hits = other.hits;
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

ShipInfo &ShipInfo::operator=(const ShipInfo &other)
{
    if (this != &other)
    {
        name = other.name;
        size = other.size;
        hits = other.hits;
    }

    return *this;
}

ShipInfo &ShipInfo::operator++()
{
    addHit();

    return *this;
}

std::ostream &operator<<(std::ostream &out, const ShipInfo &ship)
{
    out << "  " << std::left << std::setw(14) << ship.name << std::right;

    if (ship.isSunk())
    {
        out << "SUNK";
    }
    else
    {
        out << "ACTIVE";
    }

    out << " (" << ship.hits << "/" << ship.size << " hits)";

    return out;
}
