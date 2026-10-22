#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036C6A8[], lbl_8036C5B0[], lbl_8036C690[], lbl_8036D610[], lbl_8036C670[], lbl_8036C650[], lbl_8036C630[];
extern int lbl_80361410[];          // 18 two-word item descriptors
extern int lbl_8036153C[], lbl_80361550[], lbl_8036156C[], lbl_80361588[];
extern char lbl_80361544[], lbl_80361558[], lbl_80361574[], lbl_80361590[];
extern char lbl_803614A0[], lbl_803614AC[], lbl_803614BC[], lbl_803614CC[], lbl_803614DC[], lbl_803614EC[];
extern char lbl_803614F8[], lbl_8036150C[], lbl_80361520[], lbl_8036152C[], lbl_80361534[];
void fn_8012A5B4(char*, char*, char*);
void fn_8014100C(char*, char*, char*);
void fn_8015AE54(char*, char*, char*);
void fn_801512A8(char*, char*, char*);
void fn_80157BD8(char*, char*, char*);
void fn_8010936C(char*, char*, char*);
void fn_80129374(char*, char*, char*);
void fn_8013E568(char*, char*, char*);
void fn_80160770(char*, char*, char*);
void fn_80158F8C(char*, char*, char*);
void fn_8015A8D4(char*, char*, char*);
void fn_8015E044(char*, char*, char*);
void fn_8015C798(char*, char*, char*);
void fn_80161CF0(char*, char*, char*);
void fn_8000435C(char*, char*, char*);
void fn_8017C568(char*, char*, char*);
void fn_8013D680(char*, char*);
void fn_8011501C(char*, void (*)(), char*, char*, int);
void fn_80115048(char*, char*, char*, int);
void fn_80182830(); void fn_80182854(); void fn_80182878(); void fn_8018289C(); void fn_801828C0();
void fn_801827C4(); void fn_8018280C(); void fn_801827E8(); void fn_801828E4(); void fn_80182908(); void fn_8018292C();
}

// Constructor of the big HUD/menu object (a = owner at +0): 18 two-word item records at +8 (stride 0x10, vptr,
// owner, two descriptor words from lbl_80361410), the sub-page objects, four footer items at +0x2984, then
// the callbacks registered with fn_8011501C and the four string-keyed items registered with fn_80115048.
extern "C" char* fn_8012FB14(char* p, char* a) {
    F(char*, p, 8) = lbl_8036C6A8;
    F(char*, p, 4) = lbl_8036C5B0;
    F(char*, p, 0) = a;
    for (int k = 0; k < 18; k++) {
        char* it = p + 8 + k * 0x10;
        if (k != 0) F(char*, it, 0) = lbl_8036C6A8;
        F(int, it, 8) = lbl_80361410[k * 2];
        F(int, it, 0xc) = lbl_80361410[k * 2 + 1];
        F(char*, it, 4) = p;
    }
    fn_8012A5B4(p + 0x640, a, p);
    fn_8014100C(p + 0x988, a, p);
    fn_8015AE54(p + 0xac8, a, p);
    fn_801512A8(p + 0xf9c, a, p);
    fn_80157BD8(p + 0x10d4, a, p);
    fn_8010936C(p + 0x1204, a, p);
    fn_80129374(p + 0x137c, a, p);
    fn_8013E568(p + 0x14d0, a, p);
    fn_80160770(p + 0x1608, a, p);
    fn_80158F8C(p + 0x183c, a, p);
    fn_8015A8D4(p + 0x1a58, a, p);
    fn_8015E044(p + 0x1be4, a, p);
    fn_8015C798(p + 0x1de4, a, p);
    fn_80161CF0(p + 0x1fb8, a, p);
    fn_8000435C(p + 0x24c0, a, p);
    fn_8017C568(p + 0x2634, a, p);
    fn_8013D680(p + 0x28f0, a + 0x138);
    for (int k = 0; k < 4; k++) {
        char* it = p + 0x2984 + k * 0x10;
        F(char*, it, 0) = lbl_8036C690;
        F(int, it, 4) = 0;
        F(int, it, 8) = 0;
        F(int, it, 0xc) = 0;
    }
    F(char*, p, 0x29c8) = lbl_8036D610;
    F(int, p, 0x29c4) = 0;
    F(char*, p, 0x29c8) = lbl_8036C670;
    F(int, p, 0x29dc) = 0;
    F(int, p, 0x29cc) = 0;
    F(int, p, 0x29d0) = 0;
    F(int, p, 0x29d4) = 0;
    F(char*, p, 0x2a20) = lbl_8036D610;
    F(int, p, 0x2a1c) = 0;
    F(int, p, 0x2a28) = 0;
    F(int, p, 0x2a2c) = 0;
    F(char*, p, 0x2a20) = lbl_8036C650;
    F(int, p, 0x2a24) = 0;
    F(char*, p, 0x2a38) = lbl_8036D610;
    F(int, p, 0x2a34) = 0;
    F(int, p, 0x2a40) = 0;
    F(int, p, 0x2a44) = 0;
    F(char*, p, 0x2a38) = lbl_8036C630;
    F(int, p, 0x2a3c) = 0;
    F(char*, p, 0x2a50) = lbl_8036D610;
    F(int, p, 0x2a4c) = 0;
    F(char*, p, 0x2a50) = lbl_8036C630;
    F(int, p, 0x2a58) = 0;
    F(int, p, 0x2a5c) = 0;
    F(int, p, 0x2a54) = 0;
    F(char*, p, 0x2a68) = lbl_8036D610;
    F(int, p, 0x2a64) = 0;
    F(int, p, 0x2a70) = 0;
    F(int, p, 0x2a74) = 0;
    F(char*, p, 0x2a68) = lbl_8036C650;
    F(int, p, 0x2a6c) = 0;
    F(int, p, 0x27dc) = 0;
    F(int, p, 0x2828) = 0;
    F(int, p, 0x27e0) = 0;
    for (int i = 0; i < 2; i++) F(int, p, 0x2974 + i * 4) = 0;
    F(int, p, 0x297c) = 0;
    fn_8011501C(F(char*, p, 0), fn_80182830, lbl_803614A0, p, 0);
    fn_8011501C(F(char*, p, 0), fn_80182854, lbl_803614AC, p, 0);
    fn_8011501C(F(char*, p, 0), fn_80182878, lbl_803614BC, p, 0);
    fn_8011501C(F(char*, p, 0), fn_8018289C, lbl_803614CC, p, 0);
    fn_8011501C(F(char*, p, 0), fn_801828C0, lbl_803614DC, p, 0);
    fn_8011501C(F(char*, p, 0), fn_801827C4, lbl_803614EC, p, 0);
    fn_8011501C(F(char*, p, 0), fn_8018280C, lbl_803614F8, p, 0);
    fn_8011501C(F(char*, p, 0), fn_801827E8, lbl_8036150C, p, 0);
    fn_8011501C(F(char*, p, 0), fn_801828E4, lbl_80361520, p, 0);
    fn_8011501C(F(char*, p, 0), fn_80182908, lbl_8036152C, p, 0);
    fn_8011501C(F(char*, p, 0), fn_8018292C, lbl_80361534, p, 0);
    F(int, p, 0x298c) = lbl_8036153C[0];
    F(int, p, 0x2990) = lbl_8036153C[1];
    F(char*, p, 0x2988) = p;
    fn_80115048(F(char*, p, 0), p + 0x2984, lbl_80361544, 0);
    F(int, p, 0x299c) = lbl_80361550[0];
    F(int, p, 0x29a0) = lbl_80361550[1];
    F(char*, p, 0x2998) = p;
    fn_80115048(F(char*, p, 0), p + 0x2994, lbl_80361558, 0);
    F(int, p, 0x29ac) = lbl_8036156C[0];
    F(int, p, 0x29b0) = lbl_8036156C[1];
    F(char*, p, 0x29a8) = p;
    fn_80115048(F(char*, p, 0), p + 0x29a4, lbl_80361574, 0);
    F(int, p, 0x29bc) = lbl_80361588[0];
    F(int, p, 0x29c0) = lbl_80361588[1];
    F(char*, p, 0x29b8) = p;
    fn_80115048(F(char*, p, 0), p + 0x29b4, lbl_80361590, 0);
    return p;
}
