#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80273A2C(void);                 // begin loading
void fn_802739E4(int);                  // load flags
void fn_80273A54(void);                 // end loading
void* fn_80273AA0(const char*, int, int);   // find resource
int fn_8018E650(char*, const char*, ...);   // sprintf
extern const char* lbl_8039A314[];      // secret names
extern char lbl_8034FF68[];
}

// Load secret i's resource.
extern "C" void* fn_80055FF4(void*, int i) {
    char name[0x100];
    fn_8018E650(name, lbl_8034FF68, lbl_8039A314[i]);
    fn_80273A2C();
    fn_802739E4(8);
    void* r = fn_80273AA0(name, 0, 0);
    fn_80273A54();
    return r;
}
