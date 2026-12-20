#ifndef GRID_H
#define GRID_H

template <class T, int SIZE>
class Grid
{
private:
    T *values;

    int getIndex(int row, int col) const;

public:
    Grid();
    Grid(const Grid<T, SIZE> &other);
    ~Grid();

    Grid<T, SIZE> &operator=(const Grid<T, SIZE> &other);

    T &at(int row, int col);
    const T &at(int row, int col) const;

    void fill(const T &value);
    bool contains(const T &value) const;
};

#include "GridImpl.h"

#endif
