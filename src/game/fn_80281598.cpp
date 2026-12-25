#include "port/types.h"
// PORT NOTE: the stored offsets are relative to their own address (+1) and become guest addresses in place
struct Info { U16 x0; U16 flags; S32 size; };
struct Key { U16 frame; S16 value; };
struct Chan { U16 count; U16 type; GP(Key) keys; F32 scale; };
struct Track { U16 mask; U16 bone; GP(char) name; GP(Chan) chans; };
struct Anim { char name[0x10]; U16 x10; U16 count; GP(Track) tracks; S32 x18; };
struct Joint { char name[0x10]; U16 x10; U16 x12; F32 v[9]; };
struct AnimFile { U16 anims; U16 joints; GP(GP(Anim)) anim; GP(Joint) joint; };
extern "C" {
extern S32 gVirtualPool[];
int OSDisableInterrupts(void);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
void OSRestoreInterrupts(int);
int MemPool_SetCurrent(int);
void* MemAlloc(int, int);
void* Memcpy(void*, const void*, unsigned int) asm("memcpy");   // not the builtin
int Bits__CountTrailingOnes16(int mask);   // popcount
}
static inline char* Bytes(U16& v) { return (char*)&v; }
static inline void Swap16(U16& x)
{
    U16 v = x;
    U16 r;
    char* s = Bytes(v);
    char* d = Bytes(r);
    d[0] = s[1];
    d[1] = s[0];
    x = r;
}
static inline char* Bytes(S16& v) { return (char*)&v; }
static inline void Swap16(S16& x)
{
    S16 v = x;
    S16 r;
    char* s = Bytes(v);
    char* d = Bytes(r);
    d[0] = s[1];
    d[1] = s[0];
    x = r;
}
static inline void Swap32(S32& x)
{
    S32 v = x;
    S32 r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    x = r;
}
static inline void Swap32(F32& x)
{
    F32 v = x;
    F32 r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    x = r;
}
#define SWAP(x) Swap32(x)
#define SWAPP(T, x) Swap32(*(S32*)&(x))
#define FIX(T, x) if (x) x = (T*)((int)PORT_ADDR(x) + (int)PORT_ADDR(&x) + 1)
// Convert a little-endian animation file to the native layout in place (or in a fresh copy on the main heap) and turn
// the stored relative offsets into pointers. info->flags bit 0 = a copy was made.
extern "C" int fn_80281598(AnimFile* f, Info* info, GP(AnimFile)* out, S32* outsize)
{
    int s = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(s);
    int save = MemPool_SetCurrent(gVirtualPool[0]);
    AnimFile* p = (AnimFile*)MemAlloc(info->size, 8);
    MemPool_SetCurrent(save);
    s = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(s);
    if (p) {
        Memcpy(p, f, info->size);
        f = p;
    }
    Swap16(f->anims);
    Swap16(f->joints);
    SWAPP(GP(Anim), f->anim);
    SWAPP(Joint, f->joint);
    FIX(GP(Anim), f->anim);
    FIX(Joint, f->joint);
    int i;
    for (i = 0; i < f->joints; i++) {
        Joint* j = &f->joint[i];
        Swap16(j->x10);
        Swap16(j->x12);
        SWAP(j->v[0]);
        SWAP(j->v[1]);
        SWAP(j->v[2]);
        SWAP(j->v[3]);
        SWAP(j->v[4]);
        SWAP(j->v[5]);
        SWAP(j->v[6]);
        SWAP(j->v[7]);
        SWAP(j->v[8]);
    }
    for (i = 0; i < f->anims; i++) {
        SWAPP(Anim, f->anim[i]);
        FIX(Anim, f->anim[i]);
        Anim* a = f->anim[i];
        Swap16(a->x10);
        Swap16(a->count);
        SWAPP(Track, a->tracks);
        SWAP(a->x18);
        FIX(Track, a->tracks);
        for (int j = 0; j < a->count; j++) {
            Track* t = &a->tracks[j];
            Swap16(t->mask);
            Swap16(t->bone);
            SWAPP(char, t->name);
            SWAPP(Chan, t->chans);
            FIX(char, t->name);
            FIX(Chan, t->chans);
            int n = Bits__CountTrailingOnes16(t->mask);
            for (int k = 0; k < n; k++) {
                Chan* c = &t->chans[k];
                Swap16(c->count);
                Swap16(c->type);
                SWAPP(Key, c->keys);
                SWAP(c->scale);
                FIX(Key, c->keys);
                for (int l = 0; l < c->count; l++) {
                    Key* q = &c->keys[l];
                    Swap16(q->frame);
                    Swap16(q->value);
                }
            }
        }
    }
    if (p) info->flags |= 1;
    else info->flags &= ~1;
    *out = f;
    *outsize = info->size;
    return 1;
}
