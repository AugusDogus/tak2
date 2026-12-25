// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404EDC;
extern char* lbl_80405788;
extern char lbl_803521E4[];
char* fn_80055060(char*, char*, char*, int, int, int);
void fn_80054EBC(char*, char*, char*, int, int);
void fn_802602B8(char*, float);
void fn_80261150(char*, char*, int, float, float);
void fn_8006D900(void*, int, int, float, float);
}
// Play a voice-over line unless its "voiceover" record (kind 0xff00 | play count) or the flags forbid it;
// bumps the count, remembers the interrupt flag and ducks the music (owns its literals).
static inline int Busy(char* l) { return (F(int, l, 0x14c) != 0) + F(int, l, 0x178); }
extern "C" int fn_8006D5D8(char* g, char* name, unsigned flags)
{
    int play = 1;
    int stop = 0;
    char* s = fn_80055060(lbl_80404EDC + 0x15c, lbl_803521E4, name, -1, 0, 3);
    int val = 0;
    if (s) val = F(int, s, 0x3c);
    int count = val & 0xff;
    int kind = val & 0xff00;
    int nk = 0;
    if (flags == 0) flags = 1;
    if (F(int, g, 0x38d8) && !(flags & 0x200)) stop = 1;
    else if (flags & 0x8) {
        if (kind == 0x100 && count > 0) play = 0;
        nk = 0x100;
    } else if (flags & 0x10) {
        if (kind <= 0x200 && count > 0) play = 0;
        nk = 0x200;
    } else if (flags & 0x20) {
        if (kind == 0x300 && count > 0) play = 0;
        nk = 0x300;
    } else if (flags & 0x40) {
        if (kind == 0x100 && count > 2) play = 0;
        nk = 0x100;
    } else if (flags & 0x80) {
        if (kind <= 0x200 && count > 2) play = 0;
        nk = 0x200;
    } else if (flags & 0x100) {
        if (kind == 0x300 && count > 2) play = 0;
        nk = 0x300;
    }
    if (flags & 0x4) {
        char* l = lbl_80405788;
        if (Busy(l)) play = 0;
    } else if (flags & 0x1)
        stop = 1;
    if (stop) fn_802602B8(lbl_80405788 + 0xcc, 0.0f);
    if (play) {
        float vol;
        if (flags & 0x400) vol = 1.0f;
        else vol = 0.0f;
        fn_80261150(lbl_80405788 + 0xcc, name, 0, 0.0f, vol);
        if (s || (flags & 0x1f8)) {
            count++;
            if (count > 0xff) count = 0xff;
            val = nk | count;
            if (s) F(int, s, 0x3c) = val;
            else fn_80054EBC(lbl_80404EDC + 0x15c, lbl_803521E4, name, -1, val);
        }
        if (flags & 0x200) F(int, g, 0x38d8) = 1;
        else F(int, g, 0x38d8) = 0;
        if (!(flags & 0x800)) fn_8006D900(g, 1, 0, 0.5f, 0.6f);
        return 1;
    }
    return 0;
}
// ppcdiff-run: PPC_ARGS=a3=0x8 PPC_RET=fn_80055060=0x92600000 PPC_POKE=0x9260003c=0x101,a1+0x38d8=0
// ppcdiff-run: PPC_ARGS=a3=0x10 PPC_RET=fn_80055060=0x92600000 PPC_POKE=0x9260003c=0x201,a1+0x38d8=0
// ppcdiff-run: PPC_ARGS=a3=0x20 PPC_RET=fn_80055060=0x92600000 PPC_POKE=0x9260003c=0x301,a1+0x38d8=0
// ppcdiff-run: PPC_ARGS=a3=0x40 PPC_RET=fn_80055060=0x92600000 PPC_POKE=0x9260003c=0x103,a1+0x38d8=0
// ppcdiff-run: PPC_ARGS=a3=0x80 PPC_RET=fn_80055060=0x92600000 PPC_POKE=0x9260003c=0x203,a1+0x38d8=0
// ppcdiff-run: PPC_ARGS=a3=0x100 PPC_RET=fn_80055060=0x92600000 PPC_POKE=0x9260003c=0x303,a1+0x38d8=0
// ppcdiff-run: PPC_ARGS=a3=0x408 PPC_RET=fn_80055060=0x92600000 PPC_POKE=0x9260003c=0x0ff,a1+0x38d8=0
// ppcdiff-run: PPC_ARGS=a3=0x404 PPC_RET=fn_80055060=0 PPC_POKE=a1+0x38d8=0,0x80405788=0x92700000,0x9270014c=0,0x92700178=0
// ppcdiff-run: PPC_ARGS=a3=0xa01 PPC_RET=fn_80055060=0 PPC_POKE=a1+0x38d8=1
