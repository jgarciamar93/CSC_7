#include "Fleet.h"
#include <string>
#include <stdexcept>
#include "Range.h"

const int Fleet::NUM_SHIPS;

Fleet::Fleet()
{
    reset();
}

void Fleet::reset()
{
    std::string names[NUM_SHIPS] =
    {
        "Carrier", "Battleship", "Cruiser",
        "Submarine", "Destroyer"
    };

    int sizes[NUM_SHIPS] = {5, 4, 3, 3, 2};

    for (int i = 0; i < NUM_SHIPS; i++)
    {
        ships[i] = ShipInfo(names[i], sizes[i]);
    }
}

bool Fleet::hasShips() const
{
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        if (!ships[i].isSunk())
        {
            return true;
        }
    }

    return false;
}

ShipInfo &Fleet::operator[](int index)
{
    if (!inRange(index, 0, NUM_SHIPS - 1))
    {
        throw std::out_of_range("Ship index is outside the fleet.");
    }

    return ships[index];
}

const ShipInfo &Fleet::operator[](int index) const
{
    if (!inRange(index, 0, NUM_SHIPS - 1))
    {
        throw std::out_of_range("Ship index is outside the fleet.");
    }

    return ships[index];
}
