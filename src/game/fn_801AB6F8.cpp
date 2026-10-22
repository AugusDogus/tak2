#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80378678[];       // 0.001 (ms to seconds)
extern const float lbl_8037867C[];       // 0.0
extern char lbl_803D525C[];              // frame timing record
void fn_80190DEC(char*, const char*);    // strcpy
}
// Init: id, name (+0x24), extra (+0xa4); resets the global frame timing record (17 ms frames).
extern "C" void fn_801AB6F8(char* o, int id, const char* name, int extra)
{
    F(int, o, 0x10) = id;
    F(int, o, 0x1c) = 0;
    F(int, o, 0x20) = 0;
    F(int, o, 0x18) = 0;
    F(int, o, 0x14) = 0;
    if (name) fn_80190DEC(o + 0x24, name);
    F(int, o, 0xa4) = extra;
    int ms = 17;
    float dt = (float)ms * lbl_80378678[0];
    char* t = lbl_803D525C;
    F(int, t, 0x3c) = 3;
    F(int, t, 0) = 0;
    F(int, t, 0x18) = 0;
    F(float, t, 0x28) = dt;
    F(float, t, 0x30) = lbl_8037867C[0];
    F(int, t, 8) = 0;
    F(int, t, 0x10) = ms;
    F(int, t, 0x14) = 0;
    F(float, t, 0x1c) = dt;
    F(float, t, 0x20) = lbl_8037867C[0];
    F(float, t, 0x24) = lbl_8037867C[0];
    F(float, t, 0x2c) = lbl_8037867C[0];
}
