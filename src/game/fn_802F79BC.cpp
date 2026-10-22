extern "C" {
extern void* lbl_804056A0;
extern float lbl_8038A648[];
extern char lbl_8038A5DC[];
extern char lbl_8038A5E8[];
extern char lbl_8038A5F4[];
extern char lbl_8038A5FC[];
extern char lbl_8038A608[];
extern char lbl_8038A614[];
extern char lbl_8038A61C[];
extern char lbl_8038A628[];
extern char lbl_8038A634[];
extern char lbl_8038A640[];
void fn_801C211C(void*, int, int);
void fn_801C3164(void*, int, char*, char*, int, int, int, int);
void fn_801C2AE0(float, void*, int, char*, char*, int, int, int, int);
void fn_801C239C(void*, int);
void fn_801C1D78(void*, int);
int fn_802F7EA4(char*, int, int, char*);
}
extern "C" int fn_802F79BC(char* o, int a, int b) {
    fn_801C211C(lbl_804056A0, b, a);
    int i = 0;
    fn_801C3164(lbl_804056A0, b, lbl_8038A5DC, o, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8038A648[0], lbl_804056A0, b, lbl_8038A5E8, o + 0xc, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8038A648[0], lbl_804056A0, b, lbl_8038A5F4, o + 0x10, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8038A648[0], lbl_804056A0, b, lbl_8038A5FC, o + 0x14, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8038A648[0], lbl_804056A0, b, lbl_8038A608, o + 0x18, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8038A648[0], lbl_804056A0, b, lbl_8038A614, o + 0x1c, 0, 0, -1, 0);
    fn_801C3164(lbl_804056A0, b, lbl_8038A61C, o + 0x20, 0, 0, -1, 0);
    fn_801C3164(lbl_804056A0, b, lbl_8038A628, o + 0x2c, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8038A648[0], lbl_804056A0, b, lbl_8038A634, o + 0x38, 0, 0, -1, 0);
    fn_801C3164(lbl_804056A0, b, lbl_8038A640, o + 0x3c, 0, 0, -1, 0);
    char* p = o + 0x48;
    do {
        fn_802F7EA4(o, b, i, p);
        i++;
        p += 0x28;
    } while (i <= 4);
    fn_801C239C(lbl_804056A0, b);
    fn_801C1D78(lbl_804056A0, b);
    return 1;
}
