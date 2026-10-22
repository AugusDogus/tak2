#include "port/types.h"
struct Msgs { GP(void) m[2]; };
extern "C" {
extern GP(char) lbl_80404F48;              // streaming thread stack
extern char lbl_804048C0[];             // streaming thread
extern char lbl_80404BD8[], lbl_80404BF8[], lbl_80404C18[];   // message queues
extern Msgs lbl_804063E4, lbl_804063EC;
int fn_8019CB9C(void*, void* (*)(void*), void*, void*, unsigned int, int, unsigned short);   // OSCreateThread
void* fn_80055B00(void*);
void fn_8019AA28(void*, void*, int);    // OSInitMessageQueue
int OSResumeThread(void*);
}

// Start the streaming thread and its message queues.
extern "C" void fn_80055868(void*) {
    fn_8019CB9C(lbl_804048C0, fn_80055B00, 0, lbl_80404F48 + 0x2000, 0x2000, 0xe, 1);
    fn_8019AA28(lbl_80404BD8, &lbl_804063E4, 2);
    fn_8019AA28(lbl_80404BF8, &lbl_804063EC, 2);
    fn_8019AA28(lbl_80404C18, &lbl_804063EC, 2);
    OSResumeThread(lbl_804048C0);
}
