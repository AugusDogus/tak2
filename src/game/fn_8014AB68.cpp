#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803636BC[], lbl_803636DC[], lbl_803636F4[], lbl_8036370C[], lbl_80363720[], lbl_80363730[], lbl_80363748[], lbl_80363760[], lbl_80363780[], lbl_803637A0[], lbl_803637C4[], lbl_803637E0[], lbl_80363804[], lbl_80363824[], lbl_80363848[], lbl_80363864[], lbl_80363880[], lbl_80363898[], lbl_803638AC[], lbl_803638C8[], lbl_803638E4[], lbl_80363908[], lbl_8036392C[], lbl_80363954[], lbl_80363974[], lbl_8036399C[], lbl_803639C0[], lbl_803639E4[], lbl_80363A00[], lbl_80363A1C[], lbl_80363A34[], lbl_80363A48[], lbl_80363A64[], lbl_80363A80[], lbl_80363AA4[], lbl_80363AC8[], lbl_80363AF0[], lbl_80363B10[], lbl_80363B38[];
extern F32 lbl_80363B5C[], lbl_80363B60[], lbl_80363B64[], lbl_80363B68[], lbl_80363B6C[], lbl_80363B70[], lbl_80363B74[], lbl_80363B78[], lbl_80363B7C[], lbl_80363B80[], lbl_80363B84[], lbl_80363B88[], lbl_80363B90[];
extern F32 lbl_80406F70;
void fn_8011D1C4(char* tbl, char* slot, char* name, int flag, float a, float b, float c);
int fn_80281F08(int, int);
unsigned fn_802AFE64(int o);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
}
#define Reg(p, off, name, flag, a, b, c) fn_8011D1C4(F(char*, p, 0) + 0x22c, (p) + (off), name, flag, a, b, c)

// Registers the animation/state slots of the actor p (p+0x190 .. p+0x228, one entry per slot name with a flag and
// three float parameters in the shared table of its first member +0x22c) and sets up the list heads.
extern "C" void fn_8014AB68(char* p) {
    char* q = p + 8;
    F(char*, q, 0xe4) = p + 0x10c;
    F(char*, q, 0x30) = p + 0x11c;
    F(char*, q, 0) = p + 0x13c;
    Reg(p, 0x190, lbl_803636BC, 0, lbl_80363B5C[0], lbl_80363B60[0], lbl_80363B64[0]);
    Reg(p, 0x194, lbl_803636DC, 1, lbl_80363B68[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x198, lbl_803636F4, 1, lbl_80363B70[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x19c, lbl_8036370C, 1, lbl_80363B74[0], lbl_80363B60[0], lbl_80363B78[0]);
    float k = lbl_80406F70;
    Reg(p, 0x1a0, lbl_80363720, 1, lbl_80363B64[0], lbl_80363B60[0], k);
    Reg(p, 0x1a4, lbl_80363730, 0, lbl_80363B7C[0], lbl_80363B60[0], lbl_80363B74[0]);
    Reg(p, 0x1a8, lbl_80363748, 0, lbl_80363B68[0], lbl_80363B60[0], lbl_80363B74[0]);
    Reg(p, 0x1ac, lbl_80363760, 0, lbl_80363B7C[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x1b0, lbl_80363780, 0, lbl_80363B80[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x1b4, lbl_803637A0, 0, lbl_80363B60[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x1b8, lbl_803637C4, 0, lbl_80363B84[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x1bc, lbl_803637E0, 0, lbl_80363B60[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x1c0, lbl_80363804, 0, lbl_80363B70[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x1c4, lbl_80363824, 0, lbl_80363B5C[0], lbl_80363B60[0], lbl_80363B64[0]);
    Reg(p, 0x1c8, lbl_80363848, 1, lbl_80363B68[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x1cc, lbl_80363864, 1, lbl_80363B70[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x1d0, lbl_80363880, 1, lbl_80363B74[0], lbl_80363B60[0], lbl_80363B78[0]);
    Reg(p, 0x1d4, lbl_80363898, 1, lbl_80363B64[0], lbl_80363B60[0], k);
    Reg(p, 0x1d8, lbl_803638AC, 0, lbl_80363B7C[0], lbl_80363B60[0], lbl_80363B74[0]);
    Reg(p, 0x1dc, lbl_803638C8, 0, lbl_80363B68[0], lbl_80363B60[0], lbl_80363B74[0]);
    Reg(p, 0x1e0, lbl_803638E4, 0, lbl_80363B7C[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x1e4, lbl_80363908, 0, lbl_80363B80[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x1e8, lbl_8036392C, 0, lbl_80363B60[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x1ec, lbl_80363954, 0, lbl_80363B84[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x1f0, lbl_80363974, 0, lbl_80363B60[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x1f4, lbl_8036399C, 0, lbl_80363B70[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x1f8, lbl_803639C0, 0, lbl_80363B5C[0], lbl_80363B60[0], lbl_80363B64[0]);
    Reg(p, 0x1fc, lbl_803639E4, 1, lbl_80363B68[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x200, lbl_80363A00, 1, lbl_80363B70[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x204, lbl_80363A1C, 1, lbl_80363B74[0], lbl_80363B60[0], lbl_80363B78[0]);
    Reg(p, 0x208, lbl_80363A34, 1, lbl_80363B64[0], lbl_80363B60[0], k);
    Reg(p, 0x20c, lbl_80363A48, 0, lbl_80363B7C[0], lbl_80363B60[0], lbl_80363B74[0]);
    Reg(p, 0x210, lbl_80363A64, 0, lbl_80363B68[0], lbl_80363B60[0], lbl_80363B74[0]);
    Reg(p, 0x214, lbl_80363A80, 0, lbl_80363B7C[0], lbl_80363B60[0], lbl_80363B6C[0]);
    Reg(p, 0x218, lbl_80363AA4, 0, lbl_80363B80[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x21c, lbl_80363AC8, 0, lbl_80363B60[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x220, lbl_80363AF0, 0, lbl_80363B84[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x224, lbl_80363B10, 0, lbl_80363B60[0], lbl_80363B60[0], lbl_80363B70[0]);
    Reg(p, 0x228, lbl_80363B38, 0, lbl_80363B70[0], lbl_80363B60[0], lbl_80363B6C[0]);
    int h = fn_80281F08(F(int, F(char*, F(char*, p, 0), 0x80), 0x168), 0x3e80013);
    F(float, p, 0x254) = (float)fn_802AFE64(h) * lbl_80363B90[0];
}
