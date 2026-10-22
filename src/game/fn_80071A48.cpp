#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct Blk { S32 d[8]; };
struct Heap { char pad[0xc]; virtual int v0(); virtual int Probe(int); virtual void Unmount(int); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual int Read(char*, int, int); virtual void v12(); virtual int Write(char*, int); virtual void v14(); virtual void v15();
    virtual Blk Stamp(); virtual int Mount(int); virtual char* Alloc(int); virtual void Free(char*); virtual void v20();
    virtual int Create(char*); };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Levels { S32 pad0; S32 cur; S32 prev; };
struct WorldDef { char pad[8]; GP(char) title; char pad0c[0x34 - 0xc]; };
extern "C" {
extern GP(Heap) lbl_804055C0;
extern Levels lbl_803C64B4;
extern S32 lbl_803C64B8[];
extern WorldDef lbl_80399440[];
void fn_80071000(char*);
int fn_80071190(char*, int);
void fn_800711AC(char*, int);
void fn_800711D0(char*, float);
int fn_80071088(char*);
void fn_80071290(char*, int);
void fn_800714AC(char*);
void fn_80071314(char*, int);
int fn_801BFEA8(char*, int, int);
int fn_8018E650(char*, const char*, ...);
}
struct Globals { char pad0[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" Globals* lbl_80404F64;
// Save the current level's track to the memory card: build the record (with the settings block when
// +0x54 is set), checksum both blocks, mount, create "<n>. <world>" and write (owns its literals).
extern "C" int fn_80071A48(char* o)
{
    fn_80071000(o);
    Levels* l = &lbl_803C64B4;
    int t = fn_80071190(o, l->cur);
    F(char*, o, 0x20) = F(char*, o, 0x30) + t * 0xa0;
    if (F(int, o, 0x50) == 0) fn_800711AC(o, l->cur);
    char* p = lbl_80404F64->Get(0);
    if (F(int, o, 0x54)) {
        float v = F(float, p, 0x114);
        F(float, p, 0x114) = 0.0f;
        fn_800711D0(o, F(float, p, 0x21c) / F(float, p, 0x220));
        fn_80071290(o, fn_80071088(o));
        fn_800714AC(o);
        fn_80071314(o, 1);
        F(float, p, 0x114) = v;
    } else
        F(int, o, 0x1c) = F(int, o, 0x34);
    F(int, F(char*, o, 0x40), 0) = fn_801BFEA8(F(char*, o, 0x30), 0x140, 0);
    int c = fn_801BFEA8(F(char*, o, 0x34), 0x11800, 0);
    Heap* h = lbl_804055C0;
    F(int, F(char*, o, 0x40), 4) = c;
    int r = h->Mount(F(int, o, 0x28));
    if (r == 0) {
        r = lbl_804055C0->Probe(0);
        lbl_804055C0->Unmount(0);
        if (r == 0) {
            char name[0x40];
            fn_8018E650(name, "%d. %s", F(int, o, 0x48) + 1, lbl_80399440[lbl_803C64B8[0]].title);
            r = lbl_804055C0->Create(name);
            if (r == 0) r = lbl_804055C0->Write(F(char*, o, 0x40), 0x11810);
        }
        fn_80071000(o);
    }
    return r;
}
