// ppcdiff-plain: off unsteered data never carries the 0xfeedbeef magic and random sizes make the swap loop run past the step limit; steered little-endian headers below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_RET=fn_801BA0CC=0 PPC_POKE=0x81000000=0xefbeedfe,0x81000004=0,0x81000008=0,0x8100000c=0x08000000,0x81000010=0x02000000,0x81000014=0x02000000,0x81000018=0x02000000,0x8100001c=0x01000000,0x81000020=0x00010000,0x81000024=0x00020000,0x81000028=0x00030000,0x8100002c=0x00040000,0x81000030=0x00050000,0x81000034=0x00060000,0x81000038=0x00070000,0x81000310=0x03000000,0x8100030c=0x01000000,0x81000324=0x03000000,0x81000320=0xffffffff,0x81000400=0x10000000,0x81000404=0x20000000,0x82000004=0x800
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_RET=fn_801BA0CC=0 PPC_POKE=0x81000000=0xefbeedfe,0x81000004=0,0x81000008=0,0x8100000c=0x08000000,0x81000010=0x02000000,0x81000014=0x02000000,0x81000018=0x02000000,0x8100001c=0x01000000,0x81000020=0x00010000,0x81000024=0x00020000,0x81000028=0x00030000,0x8100002c=0x00040000,0x81000030=0x00050000,0x81000034=0x00060000,0x81000038=0x00070000,0x81000310=0x03000000,0x8100030c=0x01000000,0x81000324=0x03000000,0x81000320=0xffffffff,0x81000400=0x10000000,0x81000404=0x20000000,0x82000004=0x800,0x81000024=0,0x81000018=0,0x81000034=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_RET=fn_801BA0CC=0 PPC_POKE=0x81000000=0x12345678,0x82000004=0x80
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_RET=fn_801BA0CC=0x83000000 PPC_POKE=0x83000000=0,0x82000004=0x80
#include "port/types.h"
// PORT NOTE: the loaded block holds self-relative offsets that become guest addresses in place and are then read back as
// pointers; the host build needs a guest-address -> host-pointer conversion there
struct Hdr { U16 type; U16 flags; U32 size; };
struct Pair { U32 a, b; };
struct Key { U32 a, b, c; union { F32 f; S32 i; U32 u; }; S32 type; };
struct Script {
    U32 magic, w4, w8;
    U32 codeSize;           // +0x0c
    U32 nPairs;             // +0x10
    U32 nKeys;              // +0x14
    U32 nNames;             // +0x18
    U32 nLabels;            // +0x1c
    GP(U32) code;           // +0x20
    GP(Pair) pairs;         // +0x24
    GP(Key) keys;           // +0x28
    GP(U32) names;          // +0x2c
    GP(char) nameText;      // +0x30
    GP(U32) labels;         // +0x34
    GP(char) labelText;     // +0x38
};
extern "C" {
extern S32 lbl_803A693C[];
int OSDisableInterrupts(void);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
void OSRestoreInterrupts(int);
int fn_801BA014(int);
void* fn_801BA0CC(int, int);
void* Memcpy(void*, const void*, unsigned int) asm("memcpy");   // not expanded inline
}
static inline U32 Swap32(U32 v)
{
    U32 r;
    U8* s = (U8*)&v;
    U8* d = (U8*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline float SwapF(float v)
{
    F32 r;
    U8* s = (U8*)&v;
    U8* d = (U8*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline void Swap(U32& x) { x = Swap32(x); }
static inline void Swap(S32& x) { x = Swap32(x); }
static inline void Swap(F32& x) { x = SwapF(x); }
#define REL(T, x) (x) = (T)((char*)data + (U32)(x))
extern "C" int fn_80272530(Script* data, Hdr* h, GP(Script)* out, U32* outsize)
{
    int s = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(s);
    int save = fn_801BA014(lbl_803A693C[0]);
    Script* p = (Script*)fn_801BA0CC(h->size, 8);
    fn_801BA014(save);
    s = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(s);
    if (p) {
        Memcpy(p, data, h->size);
        data = p;
    }
    *out = data;
    *outsize = h->size;
    U32* w = (U32*)data;
    for (U32 i = 0; i < 15; i++) Swap(w[i]);
    U32 i;
    if (data->magic == 0xfeedbeef) {
        U32 n = data->codeSize >> 2;
        U32* code = (U32*)((char*)data + (U32)data->code);
        for (i = 0; i < n; i++) Swap(code[i]);
        REL(U32*, data->code);
        if (data->pairs) {
            REL(Pair*, data->pairs);
            for (i = 0; i < data->nPairs; i++) {
                Swap(data->pairs[i].a);
                Swap(data->pairs[i].b);
            }
        }
        if (data->keys) {
            REL(Key*, data->keys);
            for (i = 0; i < data->nKeys; i++) {
                Swap(data->keys[i].f);
                Swap(data->keys[i].b);
                Swap(data->keys[i].type);
                Swap(data->keys[i].a);
                Swap(data->keys[i].c);
            }
        }
        if (data->nNames == 0) {
            data->names = 0;
            data->nameText = 0;
        } else {
            REL(U32*, data->names);
            REL(char*, data->nameText);
            for (i = 0; i < data->nNames; i++) {
                Swap(data->names[i]);
                data->names[i] = (U32)data->nameText + data->names[i];
            }
        }
        for (i = 0; i < data->nKeys; i++) {
            if (data->keys[i].type == 3) {
                if (data->keys[i].i != -1) data->keys[i].u = data->names[data->keys[i].i];
                else data->keys[i].i = 0;
            }
        }
        if (data->labels) {
            REL(U32*, data->labels);
            REL(char*, data->labelText);
            for (i = 0; i < data->nLabels; i++) {
                Swap(data->labels[i]);
                data->labels[i] = (U32)data->labelText + data->labels[i];
            }
        }
    } else {
        for (i = 15; i < h->size >> 2; i++) Swap(w[i]);
    }
    if (p) h->flags |= 1;
    else h->flags &= ~1;
    return 1;
}
