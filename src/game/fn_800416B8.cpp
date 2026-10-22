#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Screen {
    char data[0x8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Moved();           // vtable +0x110
};
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern char lbl_8034C650[];             // sound
extern const F32 lbl_8034CD08[];
extern const F32 lbl_8034CD0C[];
char* fn_8003DB30(char*);               // current item
int fn_8003DB9C(char*, char*);          // item index
void fn_8003D960(char*);                // next item
void fn_8003D9F8(char*);                // previous item
void fn_8003DA90(char*);
void fn_8003DAA8(char*);                // last item
void fn_8003DA9C(char*);
void fn_8003D91C(char*);
void fn_8003D8E8(char*);
void fn_801C09A4(const char*, int, float, float);   // play sound
}

// Main menu "up": move within the item grid (0 -> next, 1-3 -> previous, 4 -> first).
extern "C" void fn_800416B8(Screen* s) {
    char* m = (char*)s + 0x10;
    char* cur = fn_8003DB30(m);
    if (!F(int, lbl_80404EDC, 0xac)) {
    int moved = 0;
    switch (fn_8003DB9C(m, cur)) {
    case 0:
        moved = 1;
        fn_8003D960(m);
        break;
    case 1:
    case 2:
    case 3:
        moved = 1;
        fn_8003D9F8(m);
        break;
    case 4:
        moved = 1;
        fn_8003DA90(m);
        fn_8003DA9C(m);
        break;
    }
    if (moved) {
        fn_801C09A4(lbl_8034C650, 0, lbl_8034CD08[0], lbl_8034CD0C[0]);
        s->Moved();
    }
    } else {
        fn_8003D8E8(m);
        s->Moved();
    }
}
