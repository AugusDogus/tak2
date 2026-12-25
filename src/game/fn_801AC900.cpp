#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void OSInit(void);
void DVDInit(void);
void DVDSetAutoFatalMessaging(int);
void VIInit(void);
void PADInit(void);
void CARDInit(void);
void ARInit(int*, int);
char* ARGetBaseAddress(void);                 // ARAM/heap base
void VMInit(int, char*, int);
int OSGetCurrentThread(void);
void fn_801AC9EC(void*);                 // system thread entry
int OSCreateThread(char*, void (*)(void*), void*, char*, int, int, int);   // OSCreateThread
void OSInitMessageQueue(char*, char*, int);     // OSInitMessageQueue
void OSResumeThread(char*);
}
// System start-up: OS and device libraries, a 12 MB region from the heap base, the system thread
// (4 KB stack, priority 1, detached) with its message queue, then start it.
extern "C" void fn_801AC900(char* s)
{
    OSInit();
    DVDInit();
    DVDSetAutoFatalMessaging(1);
    VIInit();
    PADInit();
    CARDInit();
    ARInit(0, 0);
    char* base = ARGetBaseAddress();
    VMInit(0x180000, base, 0xc00000);
    F(char*, s, 4) = base + 0xc00000;
    F(int, s, 0x328) = OSGetCurrentThread();
    char* stack = new char[0x1000];
    F(char*, s, 0xc) = stack;
    OSCreateThread(s + 0x10, fn_801AC9EC, s, stack + 0x1000, 0x1000, 1, 1);
    OSInitMessageQueue(s + 0x35c, s + 0x37c, 2);
    OSResumeThread(s + 0x10);
}
