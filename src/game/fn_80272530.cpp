// ppcdiff-plain: off unsteered data never carries the 0xfeedbeef magic and random sizes make the swap loop run past the step limit; steered little-endian headers below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_RET=fn_801BA0CC=0 PPC_POKE=0x81000000=0xefbeedfe,0x81000004=0,0x81000008=0,0x8100000c=0x08000000,0x81000010=0x02000000,0x81000014=0x02000000,0x81000018=0x02000000,0x8100001c=0x01000000,0x81000020=0x00010000,0x81000024=0x00020000,0x81000028=0x00030000,0x8100002c=0x00040000,0x81000030=0x00050000,0x81000034=0x00060000,0x81000038=0x00070000,0x81000310=0x03000000,0x8100030c=0x01000000,0x81000324=0x03000000,0x81000320=0xffffffff,0x81000400=0x10000000,0x81000404=0x20000000,0x82000004=0x800
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_RET=fn_801BA0CC=0 PPC_POKE=0x81000000=0xefbeedfe,0x81000004=0,0x81000008=0,0x8100000c=0x08000000,0x81000010=0x02000000,0x81000014=0x02000000,0x81000018=0x02000000,0x8100001c=0x01000000,0x81000020=0x00010000,0x81000024=0x00020000,0x81000028=0x00030000,0x8100002c=0x00040000,0x81000030=0x00050000,0x81000034=0x00060000,0x81000038=0x00070000,0x81000310=0x03000000,0x8100030c=0x01000000,0x81000324=0x03000000,0x81000320=0xffffffff,0x81000400=0x10000000,0x81000404=0x20000000,0x82000004=0x800,0x81000024=0,0x81000018=0,0x81000034=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_RET=fn_801BA0CC=0 PPC_POKE=0x81000000=0x12345678,0x82000004=0x80
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_RET=fn_801BA0CC=0x83000000 PPC_POKE=0x83000000=0,0x82000004=0x80
#include "port/types.h"
// PORT NOTE: the loaded block holds self-relative offsets that become guest addresses in place and are then read back as
// pointers ((unsigned*)data[9]); the host build needs a guest-address -> host-pointer conversion there
struct Hdr { char pad[2]; U16 flags; U32 size; };
extern "C" {
extern S32 lbl_803A693C[];
int OSDisableInterrupts(void);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
void OSRestoreInterrupts(int);
int fn_801BA014(int);
void* fn_801BA0CC(int, int);
void* memcpy(void*, const void*, ...);
}
static inline unsigned Swap(unsigned x)
{
    union { unsigned u; unsigned char b[4]; } a, c;
    a.u = x;
    c.b[0] = a.b[3];
    c.b[1] = a.b[2];
    c.b[2] = a.b[1];
    c.b[3] = a.b[0];
    return c.u;
}
static inline float SwapF(float x)
{
    union { float f; unsigned char b[4]; } a, c;
    a.f = x;
    c.b[0] = a.b[3];
    c.b[1] = a.b[2];
    c.b[2] = a.b[1];
    c.b[3] = a.b[0];
    return c.f;
}
extern "C" int fn_80272530(U32* data, Hdr* h, GP(U32)* out, U32* outsize)
{
    int s = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(s);
    int save = fn_801BA014(lbl_803A693C[0]);
    U32* p = (U32*)fn_801BA0CC(h->size, 8);
    fn_801BA014(save);
    s = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(s);
    int ok = p != 0;
    if (p) {
        memcpy(p, data, h->size);
        data = p;
    }
    *out = data;
    *outsize = h->size;
    for (int i = 0; i < 15; i++) data[i] = Swap(data[i]);
    if (data[0] == 0xfeedbeef) {
        unsigned n = data[3] >> 2;
        U32* base = (U32*)((char*)data + data[8]);
        for (unsigned i = 0; i < n; i++) base[i] = Swap(base[i]);
        data[8] = (unsigned)PORT_ADDR(data) + data[8];
        if (data[9]) {
            data[9] = (unsigned)PORT_ADDR(data) + data[9];
            for (unsigned i = 0; i < data[4]; i++) {
                U32* x = (U32*)data[9];
                x[i * 2] = Swap(x[i * 2]);
                U32* y = (U32*)data[9] + i * 2 + 1;
                *y = Swap(*y);
            }
        }
        if (data[10]) {
            data[10] = (unsigned)PORT_ADDR(data) + data[10];
            for (unsigned i = 0; i < data[5]; i++) {
                char* q = (char*)data[10] + i * 0x14;
                *(F32*)(q + 0xc) = SwapF(*(F32*)(q + 0xc));
                *(U32*)(q + 4) = Swap(*(U32*)(q + 4));
                *(U32*)(q + 0x10) = Swap(*(U32*)(q + 0x10));
                *(U32*)q = Swap(*(U32*)q);
                *(U32*)(q + 8) = Swap(*(U32*)(q + 8));
            }
        }
        if (data[6] == 0) {
            data[12] = data[6];
            data[11] = data[6];
        } else {
            data[11] = data[11] + (unsigned)PORT_ADDR(data);
            data[12] = data[12] + (unsigned)PORT_ADDR(data);
            for (unsigned i = 0; i < data[6]; i++) {
                U32* x = (U32*)data[11];
                x[i] = Swap(x[i]);
                U32* y = (U32*)data[11];
                y[i] = data[12] + y[i];
            }
        }
        for (unsigned i = 0; i < data[5]; i++) {
            char* e = (char*)data[10] + i * 0x14;
            if (*(S32*)(e + 0x10) == 3) {
                int k = *(S32*)(e + 0xc);
                if (k == -1) *(S32*)(e + 0xc) = 0;
                else *(U32*)(e + 0xc) = ((U32*)data[11])[k];
            }
        }
        if (data[13]) {
            data[13] = (unsigned)PORT_ADDR(data) + data[13];
            data[14] = (unsigned)PORT_ADDR(data) + data[14];
            for (unsigned i = 0; i < data[7]; i++) {
                U32* x = (U32*)data[13];
                x[i] = Swap(x[i]);
                U32* y = (U32*)data[13];
                y[i] = data[14] + y[i];
            }
        }
    } else {
        for (unsigned i = 15; i < (h->size >> 2); i++) data[i] = Swap(data[i]);
    }
    if (ok) h->flags |= 1;
    else h->flags &= ~1;
    return 1;
}
