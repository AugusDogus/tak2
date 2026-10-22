#include "port/types.h"
extern "C" {
extern S32 lbl_803A693C;
int OSDisableInterrupts();
int OSDisableScheduler();
int OSEnableScheduler();
void OSRestoreInterrupts(int level);
int fn_801BA014(int heap);
void* fn_801BA0CC(int size, int align);
void* memcpy(void*, const void*, unsigned);
int fn_80281F30(int mask);   // popcount
}
static inline unsigned Sw16(unsigned v) { return ((v & 0xff) << 8) | ((v >> 8) & 0xff); }
static inline unsigned Sw32(unsigned v) { return (v << 24) | ((v & 0xff00) << 8) | ((v >> 8) & 0xff00) | (v >> 24); }
#define S16F(p, off) PORT_F(U16, p, off) = Sw16(PORT_F(U16, p, off))
#define S32F(p, off) PORT_F(U32, p, off) = Sw32(PORT_F(U32, p, off))
#define FIX(p, off) if (PORT_F(U32, p, off)) PORT_F(U32, p, off) = PORT_F(U32, p, off) + (unsigned)(char*)(p) + (off) + 1
// Convert a little-endian model container to the native layout in place (optionally into a fresh copy made on the main heap): swaps every header, mesh, part and track field and turns the stored relative offsets (relative to their own address + 1) into pointers.
// info->4 = size of the container, info->2 bit 0 = set when a copy was made. *out1 = the converted container, *out2 = info->4.
extern "C" int fn_80281598(char* buf, char* info, GP(char)* out1, S32* out2)
{
    int lvl = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(lvl);
    int prev = fn_801BA014(lbl_803A693C);
    void* p = fn_801BA0CC(PORT_F(S32, info, 4), 8);
    fn_801BA014(prev);
    lvl = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(lvl);
    bool copied = p != 0;
    if (p) {
        memcpy(p, buf, PORT_F(S32, info, 4));
        buf = (char*)p;
    }
    S16F(buf, 0);
    S16F(buf, 2);
    S32F(buf, 4);
    S32F(buf, 8);
    FIX(buf, 4);
    FIX(buf, 8);
    for (int i = 0; i < PORT_F(U16, buf, 2); i++) {
        char* it = PORT_F(char*, buf, 8) + i * 0x38;
        S16F(it, 0x10);
        S16F(it, 0x12);
        for (int k = 0x14; k <= 0x34; k += 4) S32F(it, k);
    }
    for (int i = 0; i < PORT_F(U16, buf, 0); i++) {
        char* slot = PORT_F(char*, buf, 4) + i * 4;
        S32F(slot, 0);
        FIX(slot, 0);
        char* m = PORT_F(char*, slot, 0);
        S16F(m, 0x10);
        S16F(m, 0x12);
        S32F(m, 0x14);
        S32F(m, 0x18);
        FIX(m, 0x14);
        for (int j = 0; j < PORT_F(U16, m, 0x12); j++) {
            char* e = PORT_F(char*, m, 0x14) + j * 0xc;
            S16F(e, 0);
            S16F(e, 2);
            S32F(e, 4);
            S32F(e, 8);
            FIX(e, 4);
            FIX(e, 8);
            int n = fn_80281F30(PORT_F(U16, e, 0));
            for (int k = 0; k < n; k++) {
                char* f = PORT_F(char*, e, 8) + k * 0xc;
                S16F(f, 0);
                S16F(f, 2);
                S32F(f, 4);
                S32F(f, 8);
                FIX(f, 4);
                for (int l = 0; l < PORT_F(U16, f, 0); l++) {
                    char* g = PORT_F(char*, f, 4) + l * 4;
                    S16F(g, 0);
                    S16F(g, 2);
                }
            }
        }
    }
    if (copied) PORT_F(U16, info, 2) = PORT_F(U16, info, 2) | 1;
    else PORT_F(U16, info, 2) = PORT_F(U16, info, 2) & 0xfffe;
    *out1 = buf;
    *out2 = PORT_F(S32, info, 4);
    return 1;
}
