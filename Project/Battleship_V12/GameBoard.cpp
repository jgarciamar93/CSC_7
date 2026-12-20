#include "GameBoard.h"

const int GameBoard::SIZE;

GameBoard::GameBoard()
{
    shots = 0;
    hits = 0;

    clearCells();
}

GameBoard::GameBoard(const GameBoard &other)
    : cells(other.cells), fleet(other.fleet)
{
    shots = other.shots;
    hits = other.hits;

}

GameBoard::~GameBoard()
{
}

void GameBoard::clearCells()
{
    Cell empty;
    empty.space = '~';
    empty.shipID = -1;

    cells.fill(empty);
}

double GameBoard::getAccuracy() const
{
    double accuracy = 0;

    if (shots > 0)
    {
        accuracy = 100.0 * hits / shots;
    }

    return accuracy;
}

char GameBoard::getSpace(int row, int col) const
{
    return cells.at(row, col).space;
}

int GameBoard::getShipID(int row, int col) const
{
    return cells.at(row, col).shipID;
}

const ShipInfo &GameBoard::getShip(int index) const
{
    return fleet[index];
}

bool GameBoard::canPlace(int row, int col, int length, char direction) const
{
    if (!inRange(row, 0, SIZE - 1) || !inRange(col, 0, SIZE - 1))
    {
        return false;
    }

    if (direction != 'H' && direction != 'V')
    {
        return false;
    }

    if (length <= 0 || length > SIZE)
    {
        return false;
    }

    for (int i = 0; i < length; i++)
    {
        int r = row;
        int c = col;

        if (direction == 'H')
        {
            c += i;
        }
        else
        {
            r += i;
        }

        if (r >= SIZE || c >= SIZE)
        {
            return false;
        }

        if (cells.at(r, c).space != '~')
        {
            return false;
        }
    }

    return true;
}

void GameBoard::placeShip(int row, int col, int length, char direction, int id)
{
    if (id < 0 || id >= Fleet::getShipCount() ||
        fleet[id].getSize() != length ||
        !canPlace(row, col, length, direction))
    {
        return;
    }

    for (int i = 0; i < length; i++)
    {
        if (direction == 'H')
        {
            cells.at(row, col + i).space = 'S';
            cells.at(row, col + i).shipID = id;
        }
        else
        {
            cells.at(row + i, col).space = 'S';
            cells.at(row + i, col).shipID = id;
        }
    }
}

bool GameBoard::alreadyAttacked(int row, int col) const
{
    return cells.at(row, col).space == 'X' ||
           cells.at(row, col).space == 'O';
}

bool GameBoard::receiveAttack(int row, int col)
{
    if (alreadyAttacked(row, col))
    {
        return false;
    }

    shots++;

    if (cells.at(row, col).space == 'S')
    {
        cells.at(row, col).space = 'X';
        hits++;

        int id = cells.at(row, col).shipID;
        ++fleet[id];

        return true;
    }

    cells.at(row, col).space = 'O';

    return false;
}

bool GameBoard::shipsRemaining() const
{
    return fleet.hasShips();
}

GameBoard &GameBoard::operator=(const GameBoard &other)
{
    if (this != &other)
    {
        fleet = other.fleet;
        shots = other.shots;
        hits = other.hits;

        cells = other.cells;
    }

    return *this;
}
