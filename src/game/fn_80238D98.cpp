#include "port/types.h"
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
char* MemAlloc(int, int);
int OSCreateThread(void*, void*, int, char*, int, int, int);
int MemFree(void*);
void OSResumeThread(void*);
int OSIsThreadTerminated(void*);
int OSJoinThread(void*, void*);
void fn_802BF038(int, int);
int DVDGetDriveStatus(void);
int DVD__MapStatusToFileError(int, int);
int DVDCheckDisk(void);
void OSCancelThread(void*);
void BinkClose(int);
void VIWaitForRetrace(void);
int fn_80238F54(void);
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
    
    char* stack = MemAlloc(0x8000, 8);
    if (!OSCreateThread(thr, (void*)fn_80238F54, 0, stack + 0x8000, 0x8000, 0x14, 0)) {
        MemFree(stack);
        *out = 1;
        return 0;
    }
    OSResumeThread(thr);
    for (;;) {
        if (OSIsThreadTerminated(thr)) {
            OSJoinThread(thr, res);
            MemFree(stack);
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
                    BinkClose(lbl_80405FD4);
                lbl_80405FD4 = r;
                if (lbl_80405FD8)
                    fn_802BF038(lbl_80405FD8, 0);
                lbl_80405FD8 = r;
                *out = 1;
                return 1;
            }
        }
        int r = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0);
        if (r != 0 || (lbl_80405FC8 != 0 && DVDCheckDisk() != 0))
            lbl_80405FC8 = r;
        VIWaitForRetrace();
    }
}
