extern "C" {
extern char lbl_803C6B70[];             // loading thread
extern char lbl_8034C344[];
void fn_802C78D8(const char*);
int OSCreateThread(void*, void* (*)(void*), void*, void*, unsigned int, int, unsigned short);   // OSCreateThread
void* fn_80053DDC(void*);
int OSResumeThread(void*);
}

// Start the loading-screen thread on the given stack.
extern "C" void fn_80053D18(char* stack, unsigned int size) {
    fn_802C78D8(lbl_8034C344);
    OSCreateThread(lbl_803C6B70, fn_80053DDC, 0, stack + size, size, 3, 1);
    OSResumeThread(lbl_803C6B70);
}
