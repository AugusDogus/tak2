#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void Choose(int);       // vtable +0x150
};
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern U32 lbl_803D5268[];         // frame time (ms)
extern S32 lbl_80405C38;                // repeat delay running
extern F32 lbl_80405C34;              // repeat delay
extern char lbl_8034CE68[];             // "menu_select"
char* fn_8003DB30(char*);               // current item
int fn_8003DB9C(char*, char*);          // item index
int fn_8003DB54(char*);                 // activate the current item
void fn_801C09A4(const char*, int, float, float);   // play sound
}

// Menu "select": play the select sound (except for the locked items of HUD mode 13), and
// once the repeat delay has run out choose the current item.
extern "C" void fn_8004246C(Screen* s) {
    char* cur = fn_8003DB30(((char*)s + 0x10));
    float step = (float)lbl_803D5268[0] * 0.001f;
    if (cur && !lbl_80405C38 && (F(int, lbl_80404EDC, 0xac) != 13 || fn_8003DB9C(((char*)s + 0x10), cur) <= 2))
        fn_801C09A4(lbl_8034CE68, 0, 1.0f, 0.0f);
    if (!(lbl_80405C34 <= 0.0f)) {
        lbl_80405C38 = 1;
        lbl_80405C34 -= step;
    } else {
        lbl_80405C38 = 0;
        s->Choose(fn_8003DB54(((char*)s + 0x10)));
    }
}
