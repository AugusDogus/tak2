#include "port/types.h"
struct Arr {
    GP(void) data; S32 count, cap;
    ~Arr() { if (data) delete data; }
    void Free()
    {
        if (data) delete data;
        count = 0;
        cap = 0;
        data = 0;
    }
};
struct Mgr {
    char pad[0xc]; GP(void) c; char pad10[0x420]; GP(void) c430; char pad434[0x18]; GP(void) c44c;
    char pad450[0x18]; GP(void) c468; char pad46c[0x14]; GP(void) slot[20]; char pad4d0[0x70];
    GP(Arr) arr[5]; S32 size[5]; char pad568[0x60c - 0x568];
};
extern "C" {
extern Mgr lbl_803D62B4;
void fn_8028CBB4(void*);
void fn_801BAC74(void*);
void* memset(void*, int, unsigned int);
}
extern "C" void fn_8028C644(void)
{
    if (!lbl_803D62B4.c) return;
    for (int i = 0; i < 20; i++)
        if (lbl_803D62B4.slot[i]) fn_8028CBB4(lbl_803D62B4.slot[i]);
    fn_801BAC74(lbl_803D62B4.c);
    fn_801BAC74(lbl_803D62B4.c430);
    fn_801BAC74(lbl_803D62B4.c44c);
    fn_801BAC74(lbl_803D62B4.c468);
    lbl_803D62B4.arr[0]->Free();
    lbl_803D62B4.arr[1]->Free();
    lbl_803D62B4.arr[2]->Free();
    lbl_803D62B4.arr[3]->Free();
    lbl_803D62B4.arr[4]->Free();
    lbl_803D62B4.size[0] = 0;
    lbl_803D62B4.size[1] = 0;
    lbl_803D62B4.size[2] = 0;
    lbl_803D62B4.size[3] = 0;
    lbl_803D62B4.size[4] = 0;
    delete lbl_803D62B4.arr[0];
    delete lbl_803D62B4.arr[1];
    delete lbl_803D62B4.arr[2];
    delete lbl_803D62B4.arr[3];
    delete lbl_803D62B4.arr[4];
    memset(&lbl_803D62B4, 0, sizeof(Mgr));
}
