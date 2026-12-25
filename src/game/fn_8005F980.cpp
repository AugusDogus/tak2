#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036EF50[];     // vtable
extern GP(char) lbl_80404F60;      // list of these objects
void fn_8005FC1C(void*);
void CTextItem_dtor(void*, int);   // text dtor
void CMenuItem_dtor(void*, int);   // sprite dtor
}
struct MText { char d[0x1ec]; ~MText() { CTextItem_dtor(this, 2); } };
struct MSprite { char d[0x19c]; ~MSprite() { CMenuItem_dtor(this, 2); } };
struct Hud {
    char base[0x19c];
    MText t0;
    MSprite s0, s1, s2, s3, s4, s5;
    MText t1, t2, t3, t4;
    GP(Hud) next;
    ~Hud() {
        F(char*, this, 0x198) = lbl_8036EF50;
        fn_8005FC1C(this);
        if ((Hud*)lbl_80404F60 == this) {
            lbl_80404F60 = (char*)next;
        } else {
            Hud* q = (Hud*)lbl_80404F60;
            while (q->next != this) q = q->next;
            q->next = next;
        }
    }
};
// Destructor: unlink from the global list, destroy the members, then the sprite base.
extern "C" void fn_8005F980(Hud* h, int flag)
{
    h->~Hud();
    CMenuItem_dtor(h, flag);
}
