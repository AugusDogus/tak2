extern "C" {
extern int lbl_803C64B8[];
extern void* lbl_80405788;
void fn_802C7904(void);
void fn_8025B694(void*, int);
}

// Leave the front end into level 0x34.
extern "C" int fn_8003CCE8(void) {
    fn_802C7904();
    lbl_803C64B8[0] = 0x34;
    fn_8025B694(lbl_80405788, 1);
    return 4;
}
