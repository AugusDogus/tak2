extern "C" float fn_802F41D8(void* o, float a);
extern "C" float PerlinNoise__TileableNoise1(void* o, float a, float b) {
    float x = fn_802F41D8(o, a);
    float y = fn_802F41D8(o, a - b);
    return ((b - a) * x + a * y) / b;
}
