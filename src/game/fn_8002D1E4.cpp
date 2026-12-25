#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, int*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);

}
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: push the id (0x5b..0x5d) for the player's current carried kind 3..5, or -1.
extern "C" void Final__AvatarGetHeldWeapon(char* a, void* b) {
    int r;
    switch (F(int, Player0(), 0x6374)) {
    case 3: r = 0x5b; break;
    case 4: r = 0x5c; break;
    case 5: r = 0x5d; break;
    default: r = -1; break;
    }
    ts_PushInt(a, b, r);
}
