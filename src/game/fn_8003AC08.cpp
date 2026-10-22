#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LightMgr {
    char pad[0x30];
    S32 enabled;                    // +0x30
    S32 pad2;
    S32 ambient;                    // +0x38
};
extern "C" {
extern S32 lbl_80404E74;
extern S32 lbl_803D52A4[];
extern LightMgr lbl_803D617C;
void fn_80274C38(void*, int);
void fn_801BAC74(void*);                // free
void fn_8003AD7C(char*);                // free the commands
void fn_80033B54(void*, int);           // record destructor
void fn_8028B11C(void);
void fn_8028B1C4(void);
void fn_8003BA4C(char*);
void fn_8029BD18(int);
}

// Stop the running script: release its resources and commands (and the command records when
// full), undo its global effects; returns whether a script was running.
extern "C" int fn_8003AC08(char* p, int full) {
    bool was = true;
    if (!F(int, p, 0xc)) was = false;
    F(unsigned, p, 0x4c) &= ~0x800;
    if (F(void*, p, 0x40)) fn_80274C38(F(void*, p, 0x40), 0);
    if (F(void*, p, 0x44)) fn_80274C38(F(void*, p, 0x44), 0);
    if (F(void*, p, 0x48)) fn_80274C38(F(void*, p, 0x48), 0);
    if (F(void*, p, 0x4)) fn_801BAC74(F(void*, p, 0x4));
    F(int, p, 0xc) = 0;
    F(int, p, 0x40) = 0;
    F(int, p, 0x44) = 0;
    F(int, p, 0x48) = 0;
    F(int, p, 0x4) = 0;
    lbl_80404E74 = 0;
    fn_8003AD7C(p);
    if (full) {
        GP(void)* rec = &F(void*, p, 0xfc);
        for (int i = 0; i < 5; i++) {
            if (rec[i]) fn_80033B54(rec[i], 3);
            rec[i] = 0;
        }
    }
    lbl_803D52A4[0] = 100;
    if (F(unsigned, p, 0x4c) & 0x40) fn_8028B11C();
    if (F(unsigned, p, 0x4c) & 0x80) fn_8028B1C4();
    if (F(unsigned, p, 0x4c) & 0x200) lbl_803D617C.ambient = 1;
    unsigned f = F(unsigned, p, 0x4c);
    F(unsigned, p, 0x4c) = f & ~0x2c0;
    if (!(f & 0x100)) fn_8003BA4C(p);
    fn_8029BD18(0);
    F(unsigned, p, 0x4c) &= ~0x18000;
    return was;
}
