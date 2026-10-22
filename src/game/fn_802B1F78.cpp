// Bit pattern as a float.
extern "C" float fn_802B1F78(int i)
{
    union { int i; float f; } u;
    u.i = i;
    return u.f;
}
