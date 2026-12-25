#include "port/types.h"
struct RenderMode {
    S32 tvMode;
    U16 fbWidth, efbHeight, xfbHeight;   // +0x04
    char pad0a[0xf];
    unsigned char aa;                    // +0x19
    unsigned char sample[12][2];         // +0x1a
    unsigned char vfilter[7];            // +0x32
};
extern "C" int MemFree(char*);      // free
struct Node {
    GP(Node) next; GP(Node) prev; GP(char) data;
#ifdef TAK2_HOST
    void operator delete(void* p) { port_free(p, 0); }
#endif
    ~Node() { MemFree(data); }
};
struct Node2 {
    GP(Node2) prev; GP(Node2) next; GP(char) bufs[100]; S32 nBufs;   // nBufs at +0x198
#ifdef TAK2_HOST
    void operator delete(void* p) { port_free(p, 0); }
#endif
    ~Node2() { for (int i = 0; i < nBufs; i++) MemFree(bufs[i]); }
};
struct List {
    GP(Node) head; GP(Node) tail; S32 owns; S32 count;
    void RemoveHead()
    {
        Node* n = head;
        head = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        if (owns) delete n;
        else {
            n->prev = 0;
            n->next = 0;
        }
        count--;
    }
    void Clear() { while (head) RemoveHead(); }
};
struct List2 {
    GP(Node2) head; GP(Node2) tail; S32 owns; S32 count;
    void RemoveHead()
    {
        Node2* n = head;
        head = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        if (owns) delete n;
        else {
            n->prev = 0;
            n->next = 0;
        }
        count--;
    }
    void Clear() { while (head) RemoveHead(); }
};
struct FrameLists {
    List a; List2 b; S32 x20;
    void Clear() { a.Clear(); b.Clear(); x20 = 0; }
};
struct Fades { char pad[0x60]; unsigned char vsyncs; };
extern "C" {
extern GP(RenderMode) lbl_803A93D0[];       // current render mode
extern GP(void) lbl_803A93CC[];             // GX fifo
extern U16 lbl_8040609E;      // draw sync token
extern unsigned char lbl_8040609C;       // current external frame buffer
extern GP(char) lbl_80406094[2];            // external frame buffers
extern U32 lbl_80405864;            // retrace counter
extern U32 lbl_8040588C;            // frames since the last overflow report
extern GP(FrameLists) lbl_80405868;         // lists to free this frame
extern GP(FrameLists) lbl_8040586C;         // lists collecting for the next frame
extern GP(FrameLists) lbl_804060A4;
extern GP(FrameLists) lbl_804060A8;
extern S32 lbl_8040585C;
extern U32 lbl_804060A0;            // retraces since the last frame
extern Fades lbl_803D6BE0;
extern char lbl_803845EC[];              // "Graphics FIFO hang at Read = 0x%08X, Write = 0x%08X\n"
extern char lbl_80384624[];              // "  OverHi = %d, Underlow = %d, ReadIdle = %d, CmdIdle = %d, B..."
extern char lbl_8038466C[];              // "Overflow count = %d\n"
void Profiler_Start(int);                   // push heap
void Profiler_Stop(int);                   // pop heap
unsigned short fn_802B7ED8(void);
void TextureMgr__CaptureFramebufferTexture(void);
void fn_802B7E04(int);
void GXFlush(void);                  // GXFlush
void GXSetDrawSync(unsigned short);        // GXSetDrawSync
void GXGetFifoPtrs(void*, GP(char)*, GP(char)*); // GXGetFifoPtrs  // out a2=1 a3=1
void GXSetDispCopySrc(unsigned short, unsigned short, unsigned short, unsigned short);   // GXSetDispCopySrc
int GXSetDispCopyDst(unsigned short, unsigned short);   // GXSetDispCopyDst
void GXSetDispCopyYScale(float);                 // GXSetDispCopyYScale
void GXSetCopyFilter(unsigned char, unsigned char (*)[2], int, unsigned char*);   // GXSetCopyFilter
void GXCopyDisp(char*, int);            // GXCopyDisp
unsigned short GXReadDrawSync(void);        // GXReadDrawSync
void GXGetGPStatus(unsigned char*, unsigned char*, unsigned char*, unsigned char*, unsigned char*);   // GXGetGPStatus  // out a1=1 a2=1 a3=1 a4=1 a5=1
int OSReport(const char*, ...);
void fn_802B3CE0(void);
int GXGetOverflowCount(void);                   // overflow count
void GXResetOverflowCount(void);
void Heap_Delete(void*);                 // operator delete
void VIWaitForRetrace(void);
void fn_802B39F0(void);
void GXEnableBreakPt(char*);
}
static inline void CopyToXfb(RenderMode* rm, int buf)
{
    GXSetDispCopySrc(0, 0, rm->fbWidth, rm->efbHeight);
    GXSetDispCopyDst(rm->fbWidth, rm->xfbHeight);
    GXSetDispCopyYScale((float)rm->xfbHeight / (float)rm->efbHeight);
    GXSetCopyFilter(rm->aa, rm->sample, 1, rm->vfilter);
    int off = buf * 4;
    char* xfbs = (char*)lbl_80406094;
    GXCopyDisp(*(GP(char)*)(xfbs + off), 0);
    GXFlush();
}
// End the frame: wait for the GPU (reporting and stopping on a hang), copy the frame to the
// external frame buffer (before the wait unless late), free last frame's lists, pace to the
// requested number of retraces and swap the per-frame lists. late: copy after the wait.
extern "C" int gfxFifoHangCheck(int late)
{
    Profiler_Start(1);
    RenderMode* rm = lbl_803A93D0[0];
    if (fn_802B7ED8()) TextureMgr__CaptureFramebufferTexture();
    else fn_802B7E04(0);
    int buf = 0;
    unsigned short token = (lbl_8040609E + 1) | 0x8000;
    GXFlush();
    GXSetDrawSync(token);
    GXFlush();
    GXFlush();
    char* rd;
    char* wr;
    GXGetFifoPtrs(lbl_803A93CC[0], &rd, &wr);
    if (!late) CopyToXfb(rm, buf);
    else lbl_8040609E = token;
    unsigned start = lbl_80405864;
    while (GXReadDrawSync() != lbl_8040609E) {
        if (lbl_80405864 - start > 0x168) {
            char* r2;
            char* w2;
            GXGetFifoPtrs(lbl_803A93CC[0], &r2, &w2);
            unsigned char s0;
            unsigned char s1;
            unsigned char s2;
            unsigned char s3;
            unsigned char s4;
            GXGetGPStatus(&s0, &s1, &s2, &s3, &s4);
            OSReport(lbl_803845EC, r2, w2);
            OSReport(lbl_80384624, s0, s1, s2, s3, s4);
            fn_802B3CE0();
            asm volatile (".long 1");    // stop here (illegal instruction)
        }
    }
    if (++lbl_8040588C > 0x1e) {
        int k = GXGetOverflowCount();
        if (k) OSReport(lbl_8038466C, k);
        GXResetOverflowCount();
        lbl_8040588C = 0;
    }
    Profiler_Stop(1);
    FrameLists* L = lbl_80405868;
    if (L) {
        L->Clear();
    }
    Profiler_Start(2);
    if (lbl_803D6BE0.vsyncs) {
        do VIWaitForRetrace(); while (lbl_804060A0 < lbl_803D6BE0.vsyncs);
        lbl_804060A0 = 0;
    }
    Profiler_Stop(2);
    if (late) CopyToXfb(rm, buf);
    FrameLists* cur = lbl_8040586C;
    FrameLists* other = lbl_804060A4;
    lbl_80405868 = cur;
    if (cur == other) other = lbl_804060A8;
    lbl_8040586C = other;
    if (lbl_8040585C) {
        fn_802B39F0();
        lbl_8040585C = 0;
    }
    if (late) buf ^= 1;
    lbl_8040609C = buf;
    lbl_8040609E = token;
    if (!late) GXEnableBreakPt(wr);
    return 1;
}
