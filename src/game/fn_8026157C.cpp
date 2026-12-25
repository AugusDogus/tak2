#include "port/types.h"
struct Node { GP(Node) next; GP(Node) prev; S32 data; };
struct List {
    GP(Node) head;
    GP(Node) tail;
    S32 pad;
    S32 count;
    void AddHead(Node* n) {
        if (!head) {
            tail = n;
            head = n;
            n->next = 0;
            n->prev = 0;
        } else {
            n->next = head;
            n->prev = 0;
            head->prev = n;
            head = n;
        }
        count++;
    }
};
struct Hud { S32 pad; S32 size; };
struct Obj {
    char pad[0x8]; S32 i8;
    char pad1[0x64 - 0xc]; GP(S32) p64; S32 i68; S32 i6c; S32 i70; S32 i74; S32 i78;
    Node nodes[64];
    char pad2[0x4fc - 0x7c - 64 * 12];
    List freeNodes;
};
extern "C" {
extern GP(Obj) lbl_80405794;
extern GP(Hud) gEngine;
void ARQInit(void);
void AIInit(int);
void AXInit(void);
void AXSetCompressor(int);
void MIXInit(void);
void AXRegisterCallback(void*);
void AXFXSetHooks(void*, void*);
void SoundDriver__AxFrameCallback(void);
int fn_802611C0(void);
int fn_802611F8(void);
void* MemAlloc(int, int);
int MemFree(void*);
void* memset(void*, int, unsigned);
void DCStoreRange(void*, int);
void ARStartDMA(int, void*, int, int);
int ARGetDMAStatus(void);
int ARGetSize(void);
void AISetStreamVolLeft(int);
void AISetStreamVolRight(int);
void AISetStreamPlayState(int);
void fn_80262DAC(int);
}
extern "C" int fn_8026157C(Obj* o)
{
    lbl_80405794 = o;
    ARQInit();
    AIInit(0);
    AXInit();
    AXSetCompressor(0);
    MIXInit();
    AXRegisterCallback((void*)SoundDriver__AxFrameCallback);
    AXFXSetHooks((void*)fn_802611C0, (void*)fn_802611F8);
    Hud* h = gEngine;
    *(S32*)((char*)o + 0x37c) = 0;
    int a = (h->size + 7) & ~7;
    o->i68 = a;
    o->i6c = a;
    void* buf = MemAlloc(0x400, 0x20);
    memset(buf, 0, 0x400);
    DCStoreRange(buf, 0x400);
    ARStartDMA(0, buf, o->i6c, 0x400);
    while (ARGetDMAStatus()) {}
    MemFree(buf);
    int b = o->i6c + 0x400;
    o->i68 = b;
    o->i70 = b;
    int c = (ARGetSize() + 7) & ~7;
    o->i74 = c;
    o->i78 = c;
    S32* p = new int;
    *p = (int)o;
    o->p64 = p;
    if (!p) return 0;
    for (int i = 0; i < 64; i++) {
        o->nodes[i].data = 0;
        o->freeNodes.AddHead(&o->nodes[i]);
    }
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    fn_80262DAC(0);
    return 1;
}
