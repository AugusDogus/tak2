#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803727C0[];             // vtable
void fn_802CE560(void*);
void CMenuItem_dtor(void*, int);           // page dtor
void fn_802CE3F8(void*, int);           // widget dtor
}
// Member layout of the memory card screen, so that g++ itself generates the member
// destruction (its member-array loops destroy each element through the vtable).
struct Pg { char d[0x198]; virtual ~Pg(); };
struct Page { char d[0x19c]; ~Page() { CMenuItem_dtor(this, 2); } };
struct Dialog { char d[0xab0c]; ~Dialog() { fn_802CE3F8(this, 2); } };
struct Screen {
    char base[0xab0c];
    Dialog dlg;
    Page p0, p1, p2;
    Pg a[2], b[2], c[10], d[10], e[10], f[10];
    ~Screen() {
        F(char*, this, 0x198) = lbl_803727C0;
        fn_802CE560(this);
    }
};

// Memory card screen destructor (members in reverse order of construction, then the base).
extern "C" void fn_8004A2DC(Screen* w, int flag) {
    w->~Screen();
    fn_802CE3F8(w, flag);
}
