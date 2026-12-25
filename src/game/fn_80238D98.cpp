#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8019C5A0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_8019CB9C=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
struct G { char pad[0x70]; S32 f70; };
extern "C" {
extern GP(G) lbl_80405794;
extern S32 lbl_80405FDC;
extern GP(void) lbl_80405FBC;
extern S32 lbl_80405FC0;
extern S32 lbl_80405FC4;
extern S32 lbl_80405FC8;
extern S32 lbl_80405FCC;
extern S32 lbl_80405FD4;
extern U16 lbl_80405FD8;
void fn_80238BCC(int, void*);
char* fn_801BA0CC(int, int);
int fn_8019CB9C(void*, void*, int, char*, int, int, int);
void fn_801BAC74(void*);
void OSResumeThread(void*);
int fn_8019C5A0(void*);
int fn_8019D024(void*, void*);
void fn_802BF038(int, int);
int DVDGetDriveStatus(void);
int fn_801B97B0(int, int);
int DVDCheckDisk(void);
void OSCancelThread(void*);
void fn_8032C93C(int);
void VIWaitForRetrace(void);
void fn_80238F54(void);
}
extern "C" int fn_80238D98(int a, int path, S32* out, int b, int c)
{
    char buf[0x80];
    char thr[0x318];
    char res[8];
    lbl_80405FDC = (lbl_80405794->f70 + 0x1f) & ~0x1f;
    *out = 0;
    fn_80238BCC(path, buf);
    lbl_80405FBC = buf;
    lbl_80405FC0 = b;
    lbl_80405FC4 = c;
    lbl_80405FC8 = 0; lbl_80405FCC = 0;
    
    char* stack = fn_801BA0CC(0x8000, 8);
    if (!fn_8019CB9C(thr, (void*)fn_80238F54, 0, stack + 0x8000, 0x8000, 0x14, 0)) {
        fn_801BAC74(stack);
        *out = 1;
        return 0;
    }
    OSResumeThread(thr);
    for (;;) {
        if (fn_8019C5A0(thr)) {
            fn_8019D024(thr, res);
            fn_801BAC74(stack);
            if (lbl_80405FD8)
                fn_802BF038(lbl_80405FD8, 0);
            lbl_80405FD8 = 0;
            return 1;
        }
        if (lbl_80405FC8 != 0) {
            int r = lbl_80405FCC;
            if (r == 0) {
                OSCancelThread(thr);
                if (lbl_80405FD4)
                    fn_8032C93C(lbl_80405FD4);
                lbl_80405FD4 = r;
                if (lbl_80405FD8)
                    fn_802BF038(lbl_80405FD8, 0);
                lbl_80405FD8 = r;
                *out = 1;
                return 1;
            }
        }
        int r = fn_801B97B0(DVDGetDriveStatus(), 0);
        if (r != 0 || (lbl_80405FC8 != 0 && DVDCheckDisk() != 0))
            lbl_80405FC8 = r;
        VIWaitForRetrace();
    }
}
