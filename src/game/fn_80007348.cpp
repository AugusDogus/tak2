#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034582C[], lbl_80345880[], lbl_80345890[], lbl_803458A8[];
extern char lbl_80345878[], lbl_803BEC54[];
extern char lbl_803458A0[], lbl_803BEC94[];
extern char lbl_803458A0[], lbl_803BECD4[];
extern char lbl_803458B8[], lbl_803BED14[];
extern char lbl_803458B8[], lbl_803BED54[];
extern char lbl_803458C0[], lbl_803BED94[];
extern int lbl_80404D44;
extern int lbl_80404D48;
extern int lbl_80404D50;
extern int lbl_80404D54;
extern int lbl_80404D58;
extern int lbl_80404D60;
extern int lbl_80404D64;
extern int lbl_80404D68;
extern int lbl_80404D70;
extern int lbl_80404D74;
extern int lbl_80404D78;
extern int lbl_80404D80;
extern int lbl_80404D84;
extern int lbl_80404D88;
extern int lbl_80404D90;
extern int lbl_80404D94;
extern unsigned char lbl_80404D40, lbl_80404D41;
extern unsigned char lbl_80404D4C, lbl_80404D4D;
extern unsigned char lbl_80404D5C, lbl_80404D5D;
extern unsigned char lbl_80404D6C, lbl_80404D6D;
extern unsigned char lbl_80404D7C, lbl_80404D7D;
extern unsigned char lbl_80404D8C, lbl_80404D8D;
void fn_800078E4(void*);
int fn_802B102C(void*, void (*)(void*), void*, int, int, int, int*);
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);   // find node by name -> index
void* fn_8023B9D0(void*, int);                          // node by index
void fn_802AE4D8(void*, void*);
int fn_802ABC08(void*, int, const char*);
}

// Per-actor-type setup: register the update callback, then cache this type's nodes/handles.
extern "C" void Animal__InitHeadControl(char* a) {
    char* self = F(char*, a, 0xc8);
    int zero = 0;
    fn_802B102C(F(void*, F(char*, self, 0x80), 0x174), fn_800078E4, self, 3, 8, 0, &zero);
    F(unsigned, F(char*, self, 0x80), 0x104) &= ~0x800000;
    switch (F(int, self, 0x1fc)) {
    case 0x1e:
        CActor_GetBoneMatrix(self, lbl_8034582C, &lbl_80404D40);
        CActor_GetBoneMatrix(self, lbl_80345878, &lbl_80404D41);
        fn_802AE4D8(fn_8023B9D0(self, lbl_80404D40), lbl_803BEC54);
        lbl_80404D44 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345880);
        lbl_80404D48 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345890);
        break;
    case 0x28:
        CActor_GetBoneMatrix(self, lbl_8034582C, &lbl_80404D4C);
        CActor_GetBoneMatrix(self, lbl_803458A0, &lbl_80404D4D);
        fn_802AE4D8(fn_8023B9D0(self, lbl_80404D4C), lbl_803BEC94);
        lbl_80404D50 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345880);
        lbl_80404D54 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345890);
        lbl_80404D58 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_803458A8);
        break;
    case 0x1a:
        CActor_GetBoneMatrix(self, lbl_8034582C, &lbl_80404D5C);
        CActor_GetBoneMatrix(self, lbl_803458A0, &lbl_80404D5D);
        fn_802AE4D8(fn_8023B9D0(self, lbl_80404D5C), lbl_803BECD4);
        lbl_80404D60 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345880);
        lbl_80404D64 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345890);
        lbl_80404D68 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_803458A8);
        break;
    case 0x14:
        CActor_GetBoneMatrix(self, lbl_8034582C, &lbl_80404D6C);
        CActor_GetBoneMatrix(self, lbl_803458B8, &lbl_80404D6D);
        fn_802AE4D8(fn_8023B9D0(self, lbl_80404D6C), lbl_803BED14);
        lbl_80404D70 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345880);
        lbl_80404D74 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345890);
        lbl_80404D78 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_803458A8);
        break;
    case 0x15:
        CActor_GetBoneMatrix(self, lbl_8034582C, &lbl_80404D7C);
        CActor_GetBoneMatrix(self, lbl_803458B8, &lbl_80404D7D);
        fn_802AE4D8(fn_8023B9D0(self, lbl_80404D7C), lbl_803BED54);
        lbl_80404D80 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345880);
        lbl_80404D84 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345890);
        lbl_80404D88 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_803458A8);
        break;
    case 0x1f:
        CActor_GetBoneMatrix(self, lbl_8034582C, &lbl_80404D8C);
        CActor_GetBoneMatrix(self, lbl_803458C0, &lbl_80404D8D);
        fn_802AE4D8(fn_8023B9D0(self, lbl_80404D8C), lbl_803BED94);
        lbl_80404D90 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345880);
        lbl_80404D94 = fn_802ABC08(F(void*, self, 0x80), 3, lbl_80345890);
        break;
    }
}
