extern "C" {
void GXSetBlendMode(int, int, int, int);    // GXSetBlendMode(type, src, dst, op)
void fn_802B20C0(int, int);              // set render state entry
}
// Blend mode for render state 3. Ids 7 and 9 pass an uninitialised type, as the original does.
extern "C" void RenderState__SetBlendMode(int v)
{
    int type;
    int src = 0, dst = 0;
    switch (v) {
    case 7: case 9: break;
    case 6: type = 0; break;
    case 2: type = 1; src = 2; break;
    case 8: type = 1; src = 4; dst = 1; break;
    case 10: type = 1; src = 3; break;
    case 1:
    default: type = 1; src = 4; dst = 5; break;
    }
    GXSetBlendMode(type, src, dst, 5);
    fn_802B20C0(3, v);
}
