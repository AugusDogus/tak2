#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern const U16 lbl_8038B6C8[], lbl_8038B6D0[], lbl_8038B6D8[], lbl_8038B6E2[], lbl_8038B6EA[], lbl_8038B6F4[],
    lbl_8038B6FE[], lbl_8038B708[], lbl_8038B712[], lbl_8038B71C[], lbl_8038B724[], lbl_8038B72C[], lbl_8038B736[],
    lbl_8038B740[];                      // index strips
void fn_80302F10(char*, void*, const U16*, int, void*);
}
// Emits the index strips of terrain patch shape `kind` (0..5): each strip (4 or 5 indices) goes through
// fn_80302F10 with the two caller contexts.
extern "C" void fn_80302F64(char* o, int kind, void* a, void* b)
{
    switch (kind) {
    case 0:
        fn_80302F10(o, a, lbl_8038B6C8, 4, b);
        fn_80302F10(o, a, lbl_8038B6D0, 4, b);
        break;
    case 1:
        fn_80302F10(o, a, lbl_8038B6D8, 5, b);
        fn_80302F10(o, a, lbl_8038B6E2, 4, b);
        break;
    case 2:
        fn_80302F10(o, a, lbl_8038B6EA, 5, b);
        fn_80302F10(o, a, lbl_8038B6F4, 5, b);
        break;
    case 3:
        fn_80302F10(o, a, lbl_8038B6FE, 5, b);
        fn_80302F10(o, a, lbl_8038B708, 5, b);
        break;
    case 4:
        fn_80302F10(o, a, lbl_8038B712, 5, b);
        fn_80302F10(o, a, lbl_8038B71C, 4, b);
        fn_80302F10(o, a, lbl_8038B724, 4, b);
        break;
    case 5:
        fn_80302F10(o, a, lbl_8038B72C, 5, b);
        fn_80302F10(o, a, lbl_8038B736, 5, b);
        fn_80302F10(o, a, lbl_8038B740, 4, b);
        break;
    }
}
