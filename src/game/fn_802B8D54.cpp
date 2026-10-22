// Bytes per component of a GX component type (0 = u8, 1 = float).
extern "C" int fn_802B8D54(int type)
{
    switch (type) {
    case 1: return 4;
    case 0: return 1;
    }
    return 0;
}
