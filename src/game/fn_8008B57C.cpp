#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803538EC[];
extern char lbl_80353910[];
extern char lbl_80353934[];
extern char lbl_80355778[];
extern char lbl_80355788[];
extern char lbl_803557A0[];
extern char lbl_803557B8[];
extern char lbl_80355804[];
extern char lbl_80355814[];
extern char lbl_80355824[];
extern char lbl_80355834[];
extern char lbl_80355880[];
extern char lbl_80355894[];
extern char lbl_803558A8[];
int fn_801E1E04(char*, const char*, const char*);
float fn_801E1E30(char*, const char*, const char*);
char* fn_801E1E58(char*, const char*, const char*);
int fn_80190C20(char*, const char*);
}
#define MODE(off, k, ENUM) { \
    char* s = fn_801E1E58(lbl_803D55F4, k, k); \
    F(int, p, off) = 0; \
    if (s) { \
        int v; \
        ENUM \
        F(int, p, off) = v; \
    } \
    skip##off:; }
extern "C" int fn_8008B57C(char* p) {
    F(int, p, 0x768) = fn_801E1E04(lbl_803D55F4, lbl_80355778, lbl_80355778) == 1;
    F(float, p, 0x784) = fn_801E1E30(lbl_803D55F4, lbl_80355788, lbl_80355788);
    F(int, p, 0x76c) = fn_801E1E04(lbl_803D55F4, lbl_803557A0, lbl_803557A0) == 1;
    MODE(0x770, lbl_803557B8, if (fn_80190C20(s, lbl_803538EC) == 0) v = 13; else if (fn_80190C20(s, lbl_80355880) == 0) v = 14; else if (fn_80190C20(s, lbl_80353910) == 0) v = 15; else if (fn_80190C20(s, lbl_80355894) == 0) v = 16; else if (fn_80190C20(s, lbl_80353934) == 0) v = 17; else if (fn_80190C20(s, lbl_803558A8) == 0) v = 18; else goto skip0x770; )
    MODE(0x774, lbl_80355804, if (fn_80190C20(s, lbl_803538EC) == 0) v = 13; else if (fn_80190C20(s, lbl_80355880) == 0) v = 14; else if (fn_80190C20(s, lbl_80353910) == 0) v = 15; else if (fn_80190C20(s, lbl_80355894) == 0) v = 16; else if (fn_80190C20(s, lbl_80353934) == 0) v = 17; else if (fn_80190C20(s, lbl_803558A8) == 0) v = 18; else goto skip0x774; )
    MODE(0x778, lbl_80355814, if (fn_80190C20(s, lbl_803538EC) == 0) v = 13; else if (fn_80190C20(s, lbl_80355880) == 0) v = 14; else if (fn_80190C20(s, lbl_80353910) == 0) v = 15; else if (fn_80190C20(s, lbl_80355894) == 0) v = 16; else if (fn_80190C20(s, lbl_80353934) == 0) v = 17; else if (fn_80190C20(s, lbl_803558A8) == 0) v = 18; else goto skip0x778; )
    MODE(0x77c, lbl_80355824, if (fn_80190C20(s, lbl_803538EC) == 0) v = 13; else if (fn_80190C20(s, lbl_80355880) == 0) v = 14; else if (fn_80190C20(s, lbl_80353910) == 0) v = 15; else if (fn_80190C20(s, lbl_80355894) == 0) v = 16; else if (fn_80190C20(s, lbl_80353934) == 0) v = 17; else if (fn_80190C20(s, lbl_803558A8) == 0) v = 18; else goto skip0x77c; )
    MODE(0x780, lbl_80355834, if (fn_80190C20(s, lbl_803538EC) == 0) v = 13; else if (fn_80190C20(s, lbl_80355880) == 0) v = 14; else if (fn_80190C20(s, lbl_80353910) == 0) v = 15; else if (fn_80190C20(s, lbl_80355894) == 0) v = 16; else if (fn_80190C20(s, lbl_80353934) == 0) v = 17; else if (fn_80190C20(s, lbl_803558A8) == 0) v = 18; else goto skip0x780; )
    return 1;
}
