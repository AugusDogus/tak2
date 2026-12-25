#include "port/types.h"
extern "C" {
extern GP(void) lbl_804056A0;
void fn_801C211C(void*, char*, char*);
void fn_801C3164(void*, char*, const char*, char*, int, int, int, int);
int fn_801C2AE0(void*, char*, const char*, char*, int, int, int, int, float);
void fn_801C239C(void*, char*);
void fn_801C1D78(void*, char*);
int fn_802F7EA4(char*, char*, int, char*);
extern char lbl_8038A5DC[], lbl_8038A5E8[], lbl_8038A5F4[], lbl_8038A5FC[], lbl_8038A608[], lbl_8038A614[], lbl_8038A61C[], lbl_8038A628[], lbl_8038A634[], lbl_8038A640[];
}
extern "C" int fn_802F79BC(char* o, char* a, char* b) {
    fn_801C211C(lbl_804056A0, b, a);
    fn_801C3164(lbl_804056A0, b, lbl_8038A5DC, o, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, b, lbl_8038A5E8, o + 0xc, 0, 0, -1, 0, 1.0f);
    fn_801C2AE0(lbl_804056A0, b, lbl_8038A5F4, o + 0x10, 0, 0, -1, 0, 1.0f);
    fn_801C2AE0(lbl_804056A0, b, lbl_8038A5FC, o + 0x14, 0, 0, -1, 0, 1.0f);
    fn_801C2AE0(lbl_804056A0, b, lbl_8038A608, o + 0x18, 0, 0, -1, 0, 1.0f);
    fn_801C2AE0(lbl_804056A0, b, lbl_8038A614, o + 0x1c, 0, 0, -1, 0, 1.0f);
    fn_801C3164(lbl_804056A0, b, lbl_8038A61C, o + 0x20, 0, 0, -1, 0);
    fn_801C3164(lbl_804056A0, b, lbl_8038A628, o + 0x2c, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, b, lbl_8038A634, o + 0x38, 0, 0, -1, 0, 1.0f);
    fn_801C3164(lbl_804056A0, b, lbl_8038A640, o + 0x3c, 0, 0, -1, 0);
    for (int i = 0; i < 5; i++) fn_802F7EA4(o, b, i, o + 0x48 + i * 0x28);
    fn_801C239C(lbl_804056A0, b);
    fn_801C1D78(lbl_804056A0, b);
    return 1;
}
