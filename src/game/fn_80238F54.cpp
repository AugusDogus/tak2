#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_80405FBC;           // movie file
extern GP(char) lbl_80405FD4;         // open movie decoder
extern F32 lbl_80405FD0;         // start position
extern U16 lbl_80405FD8;   // video surface id
extern S32 lbl_80405FCC;
extern int (*lbl_80405FC0)(void*);   // end-of-movie callback
extern GP(void) lbl_80405FC4;
extern S32 lbl_80405FC8;           // loading screen requested
extern int (*lbl_80405FE0)(int);
extern S32 lbl_803A9380[2];        // screen size
extern F32 lbl_803D570C[12];     // quad vertices
extern F32 lbl_80380120[], lbl_80380130[], lbl_80380134[], lbl_80380138[], lbl_8038013C[], lbl_80380140[];
extern char lbl_80380114[];        // "opening.bnr"
void fn_802992A8(int);
char* fn_8032AA54(int, int);
void fn_8032CE3C(char*, int, int);
void fn_802BF038(int, int);
int fn_802BEF4C(void);
void* memset(void*, int, ...);
void fn_802BF5E4(int, int, char*, int);
char* fn_802BFD14(int);
int fn_802BFC80(int);
void fn_802B22BC(int, int, int, int, int, int, int);
void DCFlushRange(void*, int);
void fn_8031FDDC(void);
void fn_802B39F8(int, void*, int);
void fn_8032013C(void);
void fn_8032C15C(char*);
void fn_8032BA30(char*, char*, int, int, int, int, int);
void GXInvalidateTexAll(void);
void fn_802B8FE0(int, int, int);
void fn_802B328C(int);
void fn_8032C93C(char*);
void fn_8032C790(char*);
int fn_8032CB4C(char*);
int DVDOpen(char*, char*);
char* fn_801BA0CC(int, int);
int DVDReadAsyncPrio(char*, char*, int, int, int, int);
int DVDClose(char*);
int DVDCancel(char*);
void VIWaitForRetrace(void);
char* fn_801BB8D8(int);
void fn_802D208C(char*);
void fn_802D6D08(char*);
void fn_802D2230(char*, char*);
S32* fn_802C792C(void);
void fn_802D2DE0(char*, int, int, int, int, int);
void fn_802D3728(char*, int, float, float, float, float);
void fn_802D3004(char*, float, float);
void fn_802D3198(char*, float);
void fn_802D31A0(char*, float);
void fn_802D31F4(char*, int);
void fn_802D309C(char*, float, float);
void fn_802D3024(char*, float, float);
void fn_802D32EC(char*, float, float, float, float);
void fn_802D8B10(char*, float);
void fn_802D3DC0(char*);
void fn_802D2A60(char*);
void fn_8029EBC0(void);
void fn_8029EBE8(void);
void fn_802D7018(char*, int);
void fn_802C6948(float);
void fn_802D2420(void);
void fn_802D6D6C(char*, int);
void fn_802D2124(char*, int);
void fn_801BB9E0(void*);
void fn_8023960C(void);
}

// Intro movie player: opens the movie, sets up the video surface and a centred quad, then decodes and shows frames
// until the end or until the end-of-movie callback asks to stop; when the stream restarts (+0x1c) it shows the
// "opening.bnr" loading banner (a sprite widget fed by the DVD) before reopening the movie. Always returns 0.
extern "C" int fn_80238F54(void) {
    fn_802992A8(1);
    lbl_80405FD4 = fn_8032AA54(lbl_80405FBC, 0);
    if (!lbl_80405FD4) return 0;
    fn_8032CE3C(lbl_80405FD4, 0, (int)(lbl_80405FD0 * lbl_80380120[0]));
    int h = F(int, lbl_80405FD4, 4);
    int w = F(int, lbl_80405FD4, 0);
    if (lbl_80405FD8 != 0) {
        fn_802BF038(lbl_80405FD8, 0);
        lbl_80405FD8 = 0;
    }
    lbl_80405FD8 = fn_802BEF4C();
    if (lbl_80405FD8 == 0) return 0;
    char desc[0x48];
    memset(desc, 0, 0x48);
    F(int, desc, 0) = 0x1c;
    F(short, desc, 0x10) = w;
    F(short, desc, 0x12) = h;
    fn_802BF5E4(lbl_80405FD8, 0, desc, 1);
    char* buf = fn_802BFD14(lbl_80405FD8);
    int size = fn_802BFC80(lbl_80405FD8);
    fn_802B22BC(0, 1, lbl_80405FD8, 2, 0, 0, 1);
    F32* q = lbl_803D570C;
    if (w < lbl_803A9380[0] || h < lbl_803A9380[1]) {
        float fx = ((float)lbl_803A9380[0] - (float)w) / (float)lbl_803A9380[0];
        float fy = ((float)lbl_803A9380[1] - (float)h) / (float)lbl_803A9380[1];
        q[0xb] = lbl_80380138[0]; q[5] = lbl_80380138[0]; q[2] = lbl_80380138[0]; q[8] = lbl_80380138[0];
        float y = fy * lbl_80380130[0];
        float x = fx * lbl_80380130[0];
        q[4] = y;
        q[9] = x;
        q[0] = x;
        q[6] = lbl_80380134[0] - x;
        q[10] = lbl_80380134[0] - y;
        q[1] = y;
        q[3] = lbl_80380134[0] - x;
        q[7] = lbl_80380134[0] - y;
    } else {
        q[0] = lbl_80380138[0];
        q[0xb] = lbl_80380138[0]; q[5] = lbl_80380138[0]; q[2] = lbl_80380138[0]; q[8] = lbl_80380138[0];
        q[9] = lbl_80380138[0];
        q[10] = lbl_80380134[0];
        q[1] = lbl_80380138[0];
        q[2] = lbl_80380138[0];
        q[3] = lbl_80380134[0];
        q[4] = lbl_80380138[0];
        q[6] = lbl_80380134[0];
        q[7] = lbl_80380134[0];
    }
    DCFlushRange(q, 0x30);
    int pitch = w << 2;
    fn_8031FDDC();
    unsigned col = 0;
    lbl_80405FCC = 1;
    ((unsigned char*)&col)[3] = 0xff;
    int res;
    for (;;) {
        fn_802B39F8(3, &col, 0);
        fn_8032013C();
        fn_8032C15C(lbl_80405FD4);
        fn_8032BA30(lbl_80405FD4, buf, pitch, h, 0, 0, 5);
        DCFlushRange(buf, size);
        GXInvalidateTexAll();
        fn_802B8FE0(5, 0, 4);
        fn_802B328C(1);
        if (F(int, lbl_80405FD4, 0xc) != F(int, lbl_80405FD4, 8)) {
            if (lbl_80405FC0) res = lbl_80405FC0(lbl_80405FC4);
            if (res == 0) {
                fn_8032C790(lbl_80405FD4);
                if (F(int, lbl_80405FD4, 0x1c) == 0) {
                    while (fn_8032CB4C(lbl_80405FD4) != 0) {}
                    continue;
                }
                char fi[0x40];
                fn_8032C93C(lbl_80405FD4);
                lbl_80405FD4 = (char*)res;
                if (!DVDOpen(lbl_80380114, fi)) return 0;
                char* rb = fn_801BA0CC(0x20, 0x20);
                if (!DVDReadAsyncPrio(fi, rb, 0x20, 0, 0, 2)) {
                    DVDClose(fi);
                    return 0;
                }
                VIWaitForRetrace();
                char* wd = fn_801BB8D8(0x388);
                char* sub = wd + 0x19c;
                fn_802D208C(wd);
                fn_802D6D08(sub);
                fn_802D2230(wd, sub);
                fn_802D2DE0(wd, *fn_802C792C(), 0x12345678, 0, 1, 1);
                fn_802D3728(wd, 0, lbl_80380138[0], lbl_80380138[0], lbl_80380138[0], lbl_80380134[0]);
                fn_802D3728(wd, 1, lbl_80380138[0], lbl_80380138[0], lbl_80380138[0], lbl_80380134[0]);
                fn_802D3728(wd, 2, lbl_80380138[0], lbl_80380138[0], lbl_80380138[0], lbl_80380134[0]);
                fn_802D3728(wd, 3, lbl_80380138[0], lbl_80380138[0], lbl_80380138[0], lbl_80380134[0]);
                fn_802D3004(wd, lbl_80380138[0], lbl_80380138[0]);
                fn_802D3198(wd, (float)lbl_803A9380[0]);
                fn_802D31A0(wd, (float)lbl_803A9380[1]);
                fn_802D31F4(wd, 0xf00d);
                fn_802D309C(sub, lbl_80380130[0], lbl_80380130[0]);
                fn_802D3024(sub, lbl_80380130[0], lbl_80380130[0]);
                fn_802D32EC(sub, lbl_80380134[0], lbl_80380134[0], lbl_80380134[0], lbl_80380134[0]);
                fn_802D8B10(sub, lbl_8038013C[0]);
                fn_802D3DC0(wd);
                fn_802D2A60(wd);
                if (lbl_80405FC8 != 0) {
                    do {
                        fn_802B39F8(3, &col, 0);
                        fn_8029EBC0();
                        int r = lbl_80405FE0(lbl_80405FC8);
                        fn_802D7018(wd + 0x19c, r);
                        fn_802D2A60(wd);
                        fn_802C6948(lbl_80380140[0]);
                        fn_802D2420();
                        fn_8029EBE8();
                        fn_802B328C(1);
                    } while (lbl_80405FC8 != 0);
                }
                DVDCancel(fi);
                DVDClose(fi);
                if (wd) {
                    fn_802D6D6C(wd + 0x19c, 2);
                    fn_802D2124(wd, 2);
                    fn_801BB9E0(wd);
                }
                lbl_80405FD4 = fn_8032AA54(lbl_80405FBC, 0);
                if (!lbl_80405FD4) return 0;
                fn_8032CE3C(lbl_80405FD4, 0, (int)(lbl_80405FD0 * lbl_80380120[0]));
                fn_8023960C();
                fn_802B22BC(0, 1, lbl_80405FD8, 2, 0, 0, 1);
                continue;
            }
        }
        fn_8032C93C(lbl_80405FD4);
        lbl_80405FD4 = 0;
        return 0;
    }
}
