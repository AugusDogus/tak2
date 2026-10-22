#include "port/types.h"
struct Node { GP(Node) next; GP(Node) prev; S32 pad; };
struct List { GP(Node) head; GP(Node) tail; S32 pad; S32 count; };
struct Hud { S32 pad; S32 size; };
struct Obj {
    char pad[0x8]; S32 i8;
    char pad1[0x64 - 0xc]; GP(S32) p64; S32 i68; S32 i6c; S32 i70; S32 i74; S32 i78;
    Node nodes[64];
    char pad2[0x4fc - 0x7c - 64 * 12];
    GP(Node) head;
};
extern "C" {
extern GP(Obj) lbl_80405794;
extern GP(Hud) lbl_804055B0;
void ARQInit(void);
void AIInit(int);
void AXInit(void);
void fn_80311238(int);
void fn_80313B30(void);
void fn_803119B0(void*);
void fn_80313A68(void*, void*);
void fn_80262300(void);
void fn_802611C0(void);
void fn_802611F8(void);
void* fn_801BA0CC(int, int);
void fn_801BAC74(void*);
void* memset(void*, int, unsigned);
void DCStoreRange(void*, int);
void ARStartDMA(int, void*, int, int);
int ARGetDMAStatus(void);
int fn_8030E530(void);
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
    fn_80311238(0);
    fn_80313B30();
    fn_803119B0((void*)fn_80262300);
    fn_80313A68((void*)fn_802611C0, (void*)fn_802611F8);
    Hud* h = lbl_804055B0;
    *(S32*)((char*)o + 0x37c) = 0;
    int a = (h->size + 7) & ~7;
    o->i68 = a;
    o->i6c = a;
    void* buf = fn_801BA0CC(0x400, 0x20);
    memset(buf, 0, 0x400);
    DCStoreRange(buf, 0x400);
    ARStartDMA(0, buf, o->i6c, 0x400);
    while (ARGetDMAStatus()) {}
    fn_801BAC74(buf);
    int b = o->i6c + 0x400;
    o->i68 = b;
    o->i70 = b;
    int c = (fn_8030E530() + 7) & ~7;
    o->i74 = c;
    o->i78 = c;
    S32* p = new int;
    *p = (int)o;
    o->p64 = p;
    if (!p) return 0;
    List* l = (List*)((char*)o + 0x4fc);
    char* z = (char*)o + 0x84;
    Node* n = &o->nodes[0];
    int off = 0;
    for (int i = 0; i < 64; i++) {
        *(S32*)(off + (int)z) = 0;
        Node* old = o->head;
        if (!old) {
            l->tail = n;
            o->head = n;
            n->next = old;
            n->prev = old;
        } else {
            n->next = old;
            n->prev = 0;
            o->head->prev = n;
            o->head = n;
        }
        l->count++;
        n++;
        off += 12;
    }
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    fn_80262DAC(0);
    return 1;
}
