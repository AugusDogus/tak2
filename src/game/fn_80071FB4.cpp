#include "port/types.h"
struct Blk { S32 d[8]; };
struct Heap { char pad[0xc]; virtual int v0(); virtual int Probe(int); virtual void Unmount(int); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual int Read(char*, int, int); virtual void v12(); virtual int Write(char*, int); virtual void v14(); virtual void v15();
    virtual Blk Stamp(); virtual int Mount(int); virtual char* Alloc(int); virtual void Free(char*); virtual void v20();
    virtual int Create(char*); };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { S32 pad0; S32 level; S32 pad8; S32 size; char pad10[0x40 - 0x10]; S32 slot; char pad44[0x54 - 0x44]; S32 used; char rest[0xa0 - 0x58]; };
extern "C" {
extern GP(Heap) lbl_804055C0;
int fn_80071190(char*, int);
int fn_80071F20(char*, char*, char*);
int fn_80070F98(char*);
}
// Read and check the save header from the card (the level-99 track survives the read), then
// recompute the record size from the used tracks and select the saved level's track; 7 = corrupt.
extern "C" int fn_80071FB4(char* o)
{
    Track* tr = F(Track*, o, 0x30);
    char* hdr = F(char*, o, 0x40);
    int t = fn_80071190(o, 99);
    Track saved = *(Track*)(t * 0xa0 + (char*)tr);
    int r = lbl_804055C0->Mount(F(int, o, 0x28));
    if (r) return r;
    lbl_804055C0->Probe(0);
    lbl_804055C0->Unmount(0);
    r = lbl_804055C0->Read(hdr, 0x1f0, 0);
    if (r) return r;
    *(Track*)(t * 0xa0 + (char*)tr) = saved;
    if (!fn_80071F20(o, hdr, (char*)tr)) return 7;
    t = fn_80071190(o, tr->level);
    F(int, o, 8) = fn_80070F98(o);
    Track* p = tr;
    for (int i = 0; i < 3; i++, p++) {
        if (p->used && p->slot != 99) {
            int s = p->size;
            F(int, o, 8) += s + (((s ^ 0xf) + 1) & 0xf);
        }
    }
    F(Track*, o, 0x20) = &tr[t];
    return r;
}
