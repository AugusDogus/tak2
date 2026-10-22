#include "port/types.h"
extern "C" {
extern GP(char) lbl_804056A0;
extern char lbl_80389E14[], lbl_80389E24[], lbl_80389E2C[], lbl_80389E34[], lbl_80389E40[], lbl_80389E4C[], lbl_80389E54[], lbl_80389E5C[];
extern char lbl_80389E64[], lbl_80389E6C[], lbl_80389E78[], lbl_80389E84[], lbl_80389E90[], lbl_80389E9C[], lbl_80389EA4[], lbl_80389EAC[], lbl_80389EB4[];
extern F32 lbl_80389EBC[];
char* fn_802DEF58(int a, char* s, int c, char* out);
void fn_801C26E8(char* g, int b, char* name, void* d, int, int, int, int);
void fn_801C307C(char* g, int b, char* name, void* d, int, int, int, int);
void fn_801C2EC4(char* g, int b, char* name, void* d, int, int, int);
void fn_801C2AE0(char* g, int b, char* name, void* d, int, int, int, int, float);
void fn_801C3164(char* g, int b, char* name, void* d, int, int, int, int);
void fn_802DEDA8(int a, int b, char* name, void* d);
}
extern "C" void fn_802DE948(int a, int b, int c, char* d)
{
    PORT_TEMP0(char, buf[0x40]);   // handed to guest code
    fn_801C26E8(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E14, c, buf), d, 0, 0, -1, 0);
    fn_801C307C(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E24, c, buf), d + 4, 0x1f, 0, -1, 0);
    fn_801C307C(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E2C, c, buf), d + 0x24, 0x1f, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E34, c, buf), d + 0x44, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E40, c, buf), d + 0x48, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E4C, c, buf), d + 0x4c, 0, 0, -1, 0, lbl_80389EBC[0]);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E54, c, buf), d + 0x50, 0, 0, -1, 0, lbl_80389EBC[0]);
    fn_801C307C(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E5C, c, buf), d + 0x54, 0x1f, 0, -1, 0);
    fn_801C3164(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E64, c, buf), d + 0x74, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E6C, c, buf), d + 0x80, 0, 0, -1, 0, lbl_80389EBC[0]);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E78, c, buf), d + 0x84, 0, 0, -1, 0, lbl_80389EBC[0]);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E84, c, buf), d + 0x88, 0, 0, -1, 0, lbl_80389EBC[0]);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF58(a, lbl_80389E90, c, buf), d + 0x8c, 0, 0, -1, 0, lbl_80389EBC[0]);
    fn_802DEDA8(a, b, fn_802DEF58(a, lbl_80389E9C, c, buf), d + 0x90);
    fn_802DEDA8(a, b, fn_802DEF58(a, lbl_80389EA4, c, buf), d + 0xb8);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF58(a, lbl_80389EAC, c, buf), d + 0xe0, 0, 0, -1, 0, lbl_80389EBC[0]);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF58(a, lbl_80389EB4, c, buf), d + 0xe4, 0, 0, -1, 0, lbl_80389EBC[0]);
}
