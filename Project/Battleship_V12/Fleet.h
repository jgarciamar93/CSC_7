#ifndef FLEET_H
#define FLEET_H

#include "ShipInfo.h"

class Fleet
{
private:
    static const int NUM_SHIPS = 5;
    ShipInfo ships[NUM_SHIPS];

public:
    Fleet();

    static int getShipCount() { return NUM_SHIPS; }

    void reset();
    bool hasShips() const;
    ShipInfo &operator[](int index);
    const ShipInfo &operator[](int index) const;
};

#endif
