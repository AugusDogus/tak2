#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;            // game globals (+0x38c0 = debug message log)
extern char lbl_803D5340[];           // message dispatcher
extern char lbl_80346588[], lbl_803465B8[];   // debug formats
int fn_802AB650(void*, void*);
int fn_802AB544(void*, void*);        // type of the next script argument
char* fn_802AB73C(void*, void*, S32*);
void fn_801B77D8(const char*, ...);   // debug printf
void fn_801CA6EC(void*, int, int, void*, void*);
}

// Script: post message arg0 from the caller with an optional int or string argument.
extern "C" void fn_800104E8(char* a, void* b) {
    int msg = fn_802AB650(a, b);
    int data = 0;
    int own = 0;
    switch (fn_802AB544(a, b)) {
    case 1:
    case 2:
        data = fn_802AB650(a, b);
        break;
    case 3:
    case 4:
    case 5:
        data = (int)fn_802AB73C(a, b, &own);
        break;
    }
    if (F(int, lbl_80404F64, 0x38c0)) {
        fn_801B77D8(lbl_80346588, a + 0xd0, a, msg, msg & 0xffff);
        fn_801B77D8(lbl_803465B8, data);
    }
    fn_801CA6EC(lbl_803D5340, msg, data, F(void*, a, 0xc8), 0);
    if (own && data) delete[] (char*)data;
}
