#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802D703C(void*);
void fn_8003C64C(char*);                // title state 0
}

// Title state 1 (copyright): count down, then go back to state 0.
extern "C" int fn_8003C8D8(char* p, float dt) {
    if (!(F(float, p, 0xee8) <= 0.0f)) {
        F(float, p, 0xee8) -= dt;
        if (F(float, p, 0xee8) > 0.0f) return 1;
    }
    F(int, p, 0xee4) = 0;
    fn_802D703C(p + 0x18);
    fn_8003C64C(p);
    return 1;
}
