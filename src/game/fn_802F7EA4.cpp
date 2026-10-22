#include "port/types.h"
extern "C" {
extern GP(void) lbl_804056A0;
extern char lbl_8038A654[];
extern char lbl_8038A65C[];
extern char lbl_8038A660[];
extern char lbl_8038A66C[];
extern char lbl_8038A670[];
extern char lbl_8038A678[];
extern char lbl_8038A688[];
extern F32 lbl_8038A690[];
int fn_8018E650(char*, ...);
void fn_801C2EC4(void*, int, char*, F32*, int, int, int);
void fn_801C3164(void*, int, char*, F32*, int, int, int, int);
void fn_801C2AE0(float, void*, int, char*, F32*, int, int, int, int);
}
extern "C" void fn_802F7EA4(int unused, int a, unsigned i, F32* out) {
    char buf[0x100];
    if (i <= 4) {
        int n = i + 1;
        fn_8018E650(buf, lbl_8038A654, n, lbl_8038A65C);
        fn_801C2EC4(lbl_804056A0, a, buf, out, 0, -1, 0);
        fn_8018E650(buf, lbl_8038A654, n, lbl_8038A660);
        fn_801C2EC4(lbl_804056A0, a, buf, out + 1, 0, -1, 0);
        fn_8018E650(buf, lbl_8038A654, n, lbl_8038A66C);
        fn_801C3164(lbl_804056A0, a, buf, out + 2, 0, 0, -1, 0);
        fn_8018E650(buf, lbl_8038A654, n, lbl_8038A670);
        fn_801C3164(lbl_804056A0, a, buf, out + 5, 0, 0, -1, 0);
        fn_8018E650(buf, lbl_8038A654, n, lbl_8038A678);
        fn_801C2AE0(lbl_8038A690[0], lbl_804056A0, a, buf, out + 8, 0, 0, -1, 0);
        fn_8018E650(buf, lbl_8038A654, n, lbl_8038A688);
        fn_801C2AE0(lbl_8038A690[0], lbl_804056A0, a, buf, out + 9, 0, 0, -1, 0);
    }
}
