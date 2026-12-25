// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int OSEnableInterrupts(void);
void OSRestoreInterrupts(int);
void MIXUpdateSettings(void);
void AxStream__UploadBuffer(void*);
extern GP(char) lbl_80405794;
}
extern "C" void SoundDriver__AxFrameCallback(void) {
    int ie;
    char *s;
    char *obj;
    unsigned int pos;
    unsigned int cur;
    unsigned int cur2;
    unsigned int lim;
    int flag;
    int delta;
    int total;
    ie = OSEnableInterrupts();
    MIXUpdateSettings();
    if (lbl_80405794 != 0) {
        s = *(GP(char)*)(lbl_80405794 + 900);
        if (s != 0) {
            obj = *(GP(char)*)(s + 448);
            flag = 0;
            pos = *(U32*)(obj + 434);
            if (obj != 0) {
                flag = *(U16*)(obj + 326);
            }
            if (flag == 1) {
                cur = *(U32*)(s + 432);
                if (pos < cur) {
                    if (*(S32*)(s + 324) != 0) {
                        *(S32*)(s + 464) = 0;
                    }
                    AxStream__UploadBuffer(s + 192);
                } else {
                    lim = *(U32*)(s + 296) * 2;
                    if (pos >= lim && cur < lim) {
                        if (*(S32*)(s + 180) != 0) {
                            *(S32*)(s + 464) = 0;
                        }
                        AxStream__UploadBuffer(s + 48);
                    }
                }
            }
            if (flag == 1) {
                cur2 = *(U32*)(s + 432);
                if (pos < cur2) {
                    delta = *(U32*)(s + 152);
                    total = *(S32*)(s + 436);
                    delta = pos - delta;
                    delta += 0x8000;
                    delta -= cur2;
                } else {
                    total = *(S32*)(s + 436);
                    delta = pos - cur2;
                }
                total += delta;
                *(S32*)(s + 436) = total;
            }
            *(U32*)(s + 432) = pos;
        }
    }
    OSRestoreInterrupts(ie);
}
