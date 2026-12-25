extern "C" int Rand__IntInclusive(void*, int);
extern "C" int Rand__RangeInt(void* r, int a, int b)
{
    if (a <= b) return a + Rand__IntInclusive(r, b - a);
    return b + Rand__IntInclusive(r, a - b);
}
