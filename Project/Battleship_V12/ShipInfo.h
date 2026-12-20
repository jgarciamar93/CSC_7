#ifndef SHIPINFO_H
#define SHIPINFO_H

#include <string>
#include <iostream>

class ShipInfo
{
private:
    std::string name;
    int size;
    int hits;

public:
    ShipInfo();
    ShipInfo(const std::string &shipName, int shipSize);
    ShipInfo(const ShipInfo &other);
    ~ShipInfo();

    const std::string &getName() const { return name; }
    int getSize() const { return size; }
    int getHits() const { return hits; }

    void addHit();
    bool isSunk() const;

    ShipInfo &operator=(const ShipInfo &other);
    ShipInfo &operator++();
    friend std::ostream &operator<<(std::ostream &out, const ShipInfo &ship);
};

#endif
