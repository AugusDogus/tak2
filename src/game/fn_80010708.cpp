#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D5340[];           // message dispatcher
int fn_802AB650(void*, void*);
int fn_802AB544(void*, void*);        // type of the next script argument
char* fn_802AB73C(void*, void*, S32*);
void fn_801CA8D4(void*, int, int, void*);
}

// Script: post message arg0 from the caller (no debug log) with an optional int or string argument.
extern "C" void fn_80010708(char* a, void* b) {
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
    fn_801CA8D4(lbl_803D5340, msg, data, F(void*, a, 0xc8));
    if (own && data) delete[] (char*)data;
}
