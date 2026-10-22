#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
extern "C" {
void memset(void*, int, int);
extern const F32 lbl_8038B5E8[];       // 0.0
extern const F32 lbl_8038B5EC[];       // 1.0
extern const F32 lbl_8038B5F0[];       // -9.8
extern const F32 lbl_8038B5F4[];       // -1.0
extern char lbl_803E02F4[];              // global A
extern char lbl_803E0300[];              // global B
extern F32 lbl_803E0330[8];            // unit-square texture coordinates
extern F32 lbl_803E0350[8];            // unit-square texture coordinates (second copy)
extern char lbl_803E0370[];              // global C
extern char lbl_803E03C4[];              // global D (0x3838 bytes)
extern char lbl_803E3BFC[];              // global E (0x3838 bytes)
extern F32 lbl_803E7434[3];            // gravity (0, -9.8, 0)
extern F32 lbl_803E7440[3];            // down (0, -1, 0)
extern GP(void) lbl_804060D8;               // heap object made at start-up
void fn_802E7664(char*);                 // A ctor
void fn_802E7918(char*);                 // B ctor
void fn_802F39B4(char*);                 // C ctor
void fn_802F3DB4(char*);                 // D/E ctor
void* fn_802F55C8(void*);                // 0x24-byte object ctor
void fn_802EA61C(char*, int);            // member dtor
void fn_802F39E4(char*, int);            // C dtor
void fn_802E7980(char*, int);            // B dtor
void fn_80307564(char*, int);            // A dtor
}
// Element held by the ring table: owns a sub-object (+0x30) whose member at +0xc has a dtor.
struct Sub { char pad[0xc]; char member[1]; ~Sub() { fn_802EA61C(member, 2); } };
struct Item { char pad[0x30]; GP(Sub) sub; ~Item() { if (sub) delete sub; } };
struct Ring {
    GP(GP(Item)) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 owns;
    Ring(int c, int g) { data = new Item*[c]; count = 0; cap = c; grow = g; clear = 0; owns = 0; }
    ~Ring() { if (data) delete data; }
    Item*& Get(int i) {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return data[i];
    }
    void Clear() {
        if (clear && data) memset(data, 0, cap * 4);
        count = 0;
    }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    void Init() { r = new Ring(8, 8); owns = 1; }
    void Destroy() {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) {
                Item* x = r->Get(i);
                if (x) delete x;
            }
        }
        r->Clear();
        if (r) delete r;
    }
};
extern "C" RingRef lbl_803E748C[2][2];   // ring table
// Static initialisation (init != 0) / destruction (init == 0) of this TU's globals, priority 0xffff.
extern "C" void fn_80307698(int init, int prio)
{
    if (prio != 0xffff) return;
    if (init) {
        fn_802E7664(lbl_803E02F4);
        fn_802E7918(lbl_803E0300);
        float z = lbl_8038B5E8[0], o = lbl_8038B5EC[0];
        float uv[8] = { z, z, o, z, o, o, z, o };
        for (int i = 0; i < 8; i++) {
            lbl_803E0330[i] = uv[i];
            lbl_803E0350[i] = uv[i];
        }
        fn_802F39B4(lbl_803E0370);
        fn_802F3DB4(lbl_803E03C4);
        fn_802F3DB4(lbl_803E3BFC);
        lbl_803E7434[0] = z; lbl_803E7434[1] = lbl_8038B5F0[0]; lbl_803E7434[2] = z;
        lbl_803E7440[0] = z; lbl_803E7440[1] = lbl_8038B5F4[0]; lbl_803E7440[2] = z;
        lbl_804060D8 = fn_802F55C8(operator new(0x24));
        for (int a = 0; a < 2; a++)
            for (int b = 0; b < 2; b++) lbl_803E748C[a][b].Init();
    } else {
        RingRef* p = &lbl_803E748C[0][0] + 4;
        while (p != &lbl_803E748C[0][0]) (--p)->Destroy();
        fn_802F39E4(lbl_803E0370, 2);
        fn_802E7980(lbl_803E0300, 2);
        fn_80307564(lbl_803E02F4, 2);
    }
}
