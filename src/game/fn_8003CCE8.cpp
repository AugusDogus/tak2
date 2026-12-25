extern "C" {
extern int gRequestedLevel[];
extern void* gSound;
void fn_802C7904(void);
void fn_8025B694(void*, int);
}

// Leave the front end into level 0x34.
extern "C" int fn_8003CCE8(void) {
    fn_802C7904();
    gRequestedLevel[0] = 0x34;
    fn_8025B694(gSound, 1);
    return 4;
}
