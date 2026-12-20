#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include "Fleet.h"
#include "Grid.h"

class GameBoard
{
private:
    static const int SIZE = 10;

    struct Cell
    {
        char space;
        int shipID;
    };

    Grid<Cell, SIZE> cells;
    Fleet fleet;
    int shots;
    int hits;

    void clearCells();

public:
    GameBoard();
    GameBoard(const GameBoard &other);
    ~GameBoard();

    static constexpr int getBoardSize() { return SIZE; }

    int getShots() const { return shots; }
    int getHits() const { return hits; }
    int getMisses() const { return shots - hits; }
    double getAccuracy() const;
    char getSpace(int row, int col) const;
    int getShipID(int row, int col) const;
    const ShipInfo &getShip(int index) const;

    bool canPlace(int row, int col, int length, char direction) const;
    void placeShip(int row, int col, int length, char direction, int id);
    bool alreadyAttacked(int row, int col) const;
    bool receiveAttack(int row, int col);
    bool shipsRemaining() const;

    GameBoard &operator=(const GameBoard &other);
};

#endif
