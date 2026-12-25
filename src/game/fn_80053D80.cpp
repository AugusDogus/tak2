extern "C" {
extern char lbl_803C6B70[];             // loading thread
extern int lbl_80404ED4;
void OSCancelThread(void*);
void VISetBlack(int);
void VIFlush(void);
int gfxFifoHangCheck(int);
}

// Stop the loading-screen thread; blank the screen for two frames if needed.
extern "C" void fn_80053D80(void) {
    OSCancelThread(lbl_803C6B70);
    if (lbl_80404ED4) {
        VISetBlack(1);
        VIFlush();
        gfxFifoHangCheck(0);
        gfxFifoHangCheck(0);
        VISetBlack(0);
        VIFlush();
    }
}
