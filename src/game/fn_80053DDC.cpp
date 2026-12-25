#include "port/types.h"
extern "C" {
extern S32 lbl_80404ED4;
void VIWaitForRetrace(void);
int DVDGetDriveStatus(void);
int DVD__MapStatusToFileError(int, int);              // drive status -> message code
void* Heap_New(unsigned int);        // operator new
void Heap_Delete(void*);                // operator delete
char* fn_8004F378(unsigned int);        // message text
void fn_802D2420(void);
void fn_80299188(void);
void CTextItem_dtor(void*, int);           // text dtor
}
inline void* operator new(unsigned int n) { return Heap_New(n); }
inline void operator delete(void* p) { Heap_Delete(p); }

struct Text {
    char data[0x1ec];
    Text() asm("CTextItem_ctor");
    ~Text() { CTextItem_dtor(this, 2); }
    void SetAnchor(float, float) asm("CMenuItem_SetSize");
    void SetPos(float, float) asm("fn_802D3024");
    void SetColor(float, float, float, float) asm("CMenuItem_SetColor");
    void SetText(const char*) asm("CTextItem_SetText");
    void SetWidth(float) asm("fn_802D8B10");
    void Draw() asm("CMenuItem_Draw");
};
struct Message {
    Text text;
};

// Loading-screen thread: while the disc reports a problem, draw its message each frame.
extern "C" void* fn_80053DDC(void*) {
    int last = 0;
    int shown = 0;                      // set but never read
    for (;;) {
        VIWaitForRetrace();
        int r = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0);
        if (r) {
            lbl_80404ED4 = 1;
            Message* m = new Message;
            m->text.SetAnchor(0.5f, 0.5f);
            m->text.SetPos(0.5f, 0.5f);
            m->text.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            m->text.SetText(fn_8004F378(r));
            m->text.SetWidth(512.0f);
            m->text.Draw();
            fn_802D2420();
            fn_80299188();
            delete m;
            shown = 1;
        } else if (last) {
            fn_80299188();
        }
        if (!r) shown = 0;
        last = r;
    }
}
