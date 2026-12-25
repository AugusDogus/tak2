#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gGame;
int CPersistentData_GetInt(char*, char*);
void fn_80086FA8(char*, int);
}
// Whether the pickup is available: state 1 = collected flag, state 4 = unlocked (no lock, or its
// setting is on) and spawns it when not collected.
extern "C" int fn_80087078(char* o)
{
    int r = 1;
    int st = F(int, o, 0x4ec);
    switch (st) {
    case 4:
        r = 0;
        if (F(int, o, 0x53c) == 0 && (F(int, o, 0x540) == 0 || CPersistentData_GetInt(gGame + 0x15c, o + 0x544))) r = 1;
        if (r && !F(int, o, 0x534)) fn_80086FA8(o, 0);
        break;
    case 1:
        r = F(int, o, 0x534);
        break;
    }
    return r;
}
