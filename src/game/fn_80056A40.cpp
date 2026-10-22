#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Icons { S32 a; GP(void) icon; char pad[8]; };
extern "C" {
extern char lbl_804048C0[];             // streaming thread
extern Icons lbl_804048B0;
extern char lbl_80404BF8[], lbl_80404C18[];   // message queues
extern GP(void) lbl_804058E4;
extern GP(void) lbl_80404F18;
extern GP(void) lbl_80404F1C;
extern GP(void) lbl_80404F20;
extern GP(void) lbl_80404F24;
extern GP(void) lbl_80404F28;
extern GP(void) lbl_80404F2C;
extern GP(void) lbl_80404F04;
extern GP(void) lbl_80404F08;
extern GP(void) lbl_80404F0C;
extern GP(void) lbl_80404F10;
extern GP(void) lbl_80404F14;
extern S32 lbl_80404F00;
extern GP(void) lbl_8040639C;
extern F32 lbl_80350004[];
int OSSuspendThread(void*);
int OSResumeThread(void*);
void VIWaitForRetrace(void);
void fn_8029F9D8(void*);                // free icon
void fn_80299590(int, int, int);
void fn_80299ED0(void);
int fn_80299860(int);
int fn_8019AB50(void*, void*, int);     // OSReceiveMessage
int fn_8019AA88(void*, void*, int);     // OSSendMessage
void fn_802BD578(void*, int);
void fn_80299160(int);
void fn_802AD470(void*, float);
void fn_8029FA4C(int);
void fn_8029F260(void*);
void fn_8029D4F8(void);
void fn_80294BF0(void*);
void fn_8028C858(int);
void fn_8029A82C(void*);
void fn_8029B7E8(int);
void fn_8028AAE8(void);
void fn_80055A98(void*);
}
#define RELEASE(x) { if (x) fn_80294BF0(x); (x) = 0; }

// Stop streaming: wait for the streaming thread to finish, fade the sound, release the
// level's streams and tear down the title scene.
extern "C" void fn_80056A40(void* h) {
    OSSuspendThread(lbl_804048C0);
    Icons* ic = &lbl_804048B0;
    if (ic->icon) {
        fn_8029F9D8(ic->icon);
        ic->icon = 0;
    }
    fn_80299590(0, 0, 0);
    fn_80299ED0();
    OSResumeThread(lbl_804048C0);
    while (fn_80299860(0)) VIWaitForRetrace();
    void* msg = 0;
    fn_8019AA88(lbl_80404BF8, 0, 1);
    fn_8019AB50(lbl_80404C18, &msg, 1);
    fn_802BD578(lbl_804058E4, 0xf);
    fn_80299160(4);
    fn_802AD470(lbl_80404F1C, lbl_80350004[0]);
    fn_802AD470(lbl_80404F20, lbl_80350004[0]);
    fn_802AD470(lbl_80404F24, lbl_80350004[0]);
    fn_802AD470(lbl_80404F28, lbl_80350004[0]);
    fn_802AD470(lbl_80404F2C, lbl_80350004[0]);
    fn_8029FA4C(1);
    fn_8029F260(lbl_80404F18);
    fn_8029D4F8();
    RELEASE(lbl_80404F04);
    RELEASE(lbl_80404F08);
    RELEASE(lbl_80404F0C);
    RELEASE(lbl_80404F10);
    RELEASE(lbl_80404F14);
    fn_8028C858(0);
    fn_8029A82C(lbl_8040639C);
    fn_8029B7E8(0);
    fn_8028AAE8();
    fn_80055A98(h);
    lbl_80404F00 = 0;
}
