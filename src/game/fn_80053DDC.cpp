#include "port/types.h"
// ppcdiff-noreturn: thread loop (for (;;) never returns); runs are compared on the calls made before the step limit
extern "C" {
extern S32 lbl_80404ED4;
void VIWaitForRetrace(void);
int DVDGetDriveStatus(void);
int fn_801B97B0(int, int);              // drive status -> message code
void* fn_801BB8D8(unsigned int);        // operator new
void fn_802D6D08(void*);                // text ctor
void fn_802D309C(void*, float, float);
void fn_802D3024(void*, float, float);
void fn_802D32EC(void*, float, float, float, float);   // colour
char* fn_8004F378(unsigned int);        // message text
void fn_802D7018(void*, const char*);   // set text
void fn_802D8B10(void*, float);
void fn_802D2A60(void*);
void fn_802D2420(void);
void fn_80299188(void);
void fn_802D6D6C(void*, int);           // text dtor
void fn_801BB9E0(void*);                // operator delete
}

// Loading-screen thread: while the disc reports a problem, draw its message each frame.
extern "C" void* fn_80053DDC(void*) {
    int p = 0;
    for (;;) {
        VIWaitForRetrace();
        int r = fn_801B97B0(DVDGetDriveStatus(), 0);
        if (r) {
            lbl_80404ED4 = 1;
            p = (int)fn_801BB8D8(0x1ec);
            fn_802D6D08((void*)p);
            fn_802D309C((void*)p, 0.5f, 0.5f);
            fn_802D3024((void*)p, 0.5f, 0.5f);
            fn_802D32EC((void*)p, 1.0f, 1.0f, 1.0f, 1.0f);
            fn_802D7018((void*)p, fn_8004F378(r));
            fn_802D8B10((void*)p, 512.0f);
            fn_802D2A60((void*)p);
            fn_802D2420();
            fn_80299188();
            if ((void*)p) {
                fn_802D6D6C((void*)p, 2);
                fn_801BB9E0((void*)p);
            }
        } else if (p) {
            fn_80299188();
        }
        p = r;
    }
}
