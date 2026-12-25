static inline bool InRange(int i, int last)
{
    if (i >= 0 && i <= last) return true;
    return false;
}
extern "C" bool fn_802618C0(void*, int i)
{
    return InRange(i, 1);
}
