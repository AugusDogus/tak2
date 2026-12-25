#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Heap { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual char* Alloc(int); virtual void Free(char*); };
struct Settings { char pad[0x500c]; virtual int Size(); virtual void Save(char*, int); };
struct Levels { S32 pad0; S32 cur; S32 prev; };
extern "C" {
extern GP(Heap) gGfx;
extern Levels lbl_803C64B4;
extern S32 gRequestedLevel[];
extern GP(char) gGame;
extern GP(char) gWorld;
char* fn_801CF2D0(char*, char*);
void fn_80073B24(char*, int);
void fn_8006D858(char*, int);
}
static inline Settings* Cfg(char* m) { Settings* s = (Settings*)(m + 0x15c); return s; }
// Write the settings block (level slot 98) into track 1: from `buf` when given, else from the stored copy.
extern "C" void fn_80071314(char* o, int buf)
{
    Levels* l = &lbl_803C64B4;
    char* t20 = F(char*, o, 0x20);
    int cur = l->cur;
    char* t18 = F(char*, o, 0x18);
    l->cur = 98;
    F(char*, o, 0x20) = F(char*, o, 0x30) + 0xa0;
    F(int, F(char*, o, 0x20), 0x40) = l->cur;
    if (buf) {
        int n = Cfg(gGame)->Size();
        Heap* h = gGfx;
        F(int, F(char*, o, 0x20), 8) = n;
        char* d = h->Alloc(F(int, F(char*, o, 0x20), 8));
        char* m = gGame;
        F(char*, o, 0x18) = d;
        Cfg(m)->Save(d, buf);
        fn_80073B24(o, l->cur);
    } else {
        F(char*, o, 0x18) = gGfx->Alloc(F(int, F(char*, o, 0x20), 8));
        char* d = fn_801CF2D0(F(char*, o, 0x34) + F(int, F(char*, o, 0x20), 0x5c), F(char*, o, 0x18));
        char* m = gGame;
        F(char*, o, 0x18) = d;
        Cfg(m)->Save(d, 0);
    }
    if (!buf) fn_8006D858(gWorld, 0x300);
    gGfx->Free(F(char*, o, 0x18));
    gRequestedLevel[0] = cur;
    F(char*, o, 0x18) = t18;
    F(char*, o, 0x20) = t20;
}
