#ifndef GAME_INLINE_WATER_H
#define GAME_INLINE_WATER_H
#include "game/functions.h"
#include "game/water.h"

// Value of a map at a point of the unit square, bilinear between the four values around it.
template <class T> T WaterPoolMap<T>::Sample(float u, float v)
{
    int width = this->width;
    float scale = (float)cells;
    float x = u * scale;
    float y = v * scale;
    int x0 = (int)x;
    int x1 = x0 + 1;
    int y0 = (int)y;
    int row0 = y0 * width;
    int row1 = (y0 + 1) * width;
    x -= (float)x0;
    y -= (float)y0;
    T v00 = data[x0 + row0];
    T v10 = data[x1 + row0];
    T v11 = data[x1 + row1];
    T v01 = data[x0 + row1];
    return (T)(v00 * ((1.0f - x) * (1.0f - y)) + v10 * (x * (1.0f - y)) + v11 * (x * y) + v01 * ((1.0f - x) * y));
}

template <class T> WaterPoolMap<T>::~WaterPoolMap()
{
    if (data) MemFree(data);
}

// Every file with this header has both functions; SN's linker kept the first copy of the code, but the constants of all.
template F32 WaterPoolMap<F32>::Sample(float u, float v);
template U8 WaterPoolMap<U8>::Sample(float u, float v);

#endif
