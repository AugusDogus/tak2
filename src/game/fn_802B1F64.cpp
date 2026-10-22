// Float as its bit pattern (render state values are words).
extern "C" int fn_802B1F64(float f)
{
    union { float f; int i; } u;
    u.f = f;
    return u.i;
}
