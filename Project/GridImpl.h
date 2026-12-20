#ifndef GRIDIMPL_H
#define GRIDIMPL_H

#include <algorithm>
#include <stdexcept>
#include "Range.h"

template <class T, int SIZE>
Grid<T, SIZE>::Grid()
{
    values = new T[SIZE * SIZE]();
}

template <class T, int SIZE>
Grid<T, SIZE>::Grid(const Grid<T, SIZE> &other)
    : Grid()
{
    std::copy(other.values, other.values + SIZE * SIZE, values);
}

template <class T, int SIZE>
Grid<T, SIZE>::~Grid()
{
    delete [] values;
}

template <class T, int SIZE>
Grid<T, SIZE> &Grid<T, SIZE>::operator=(const Grid<T, SIZE> &other)
{
    if (this != &other)
    {
        std::copy(other.values, other.values + SIZE * SIZE, values);
    }

    return *this;
}

template <class T, int SIZE>
int Grid<T, SIZE>::getIndex(int row, int col) const
{
    if (!inRange(row, 0, SIZE - 1) || !inRange(col, 0, SIZE - 1))
    {
        throw std::out_of_range("Grid position is outside the board.");
    }

    return row * SIZE + col;
}

template <class T, int SIZE>
T &Grid<T, SIZE>::at(int row, int col)
{
    return values[getIndex(row, col)];
}

template <class T, int SIZE>
const T &Grid<T, SIZE>::at(int row, int col) const
{
    return values[getIndex(row, col)];
}

template <class T, int SIZE>
void Grid<T, SIZE>::fill(const T &value)
{
    std::fill(values, values + SIZE * SIZE, value);
}

template <class T, int SIZE>
bool Grid<T, SIZE>::contains(const T &value) const
{
    return std::find(values, values + SIZE * SIZE, value) !=
           values + SIZE * SIZE;
}

#endif
