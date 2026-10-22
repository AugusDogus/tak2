#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801B6AF8(char* s, float dt) {
    if (F(int, s, 4)) return;
    float t = F(float, s, 0x28) + dt;
    F(float, s, 0x28) = t;
    if (F(int, s, 8) && !(t < F(float, s, 0x2c))) F(int, s, 0) = F(int, s, 4);
}
