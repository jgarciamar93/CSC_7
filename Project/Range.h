#ifndef RANGE_H
#define RANGE_H

template <class T>
bool inRange(T value, T minimum, T maximum)
{
    return value >= minimum && value <= maximum;
}

#endif
