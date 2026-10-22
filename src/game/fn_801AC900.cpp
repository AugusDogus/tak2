#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void OSInit(void);
void DVDInit(void);
void DVDSetAutoFatalMessaging(int);
void VIInit(void);
void PADInit(void);
void CARDInit(void);
void ARInit(int*, int);
char* fn_8030E528(void);                 // ARAM/heap base
void fn_803279A8(int, char*, int);
int fn_8019C594(void);
void fn_801AC9EC(void*);                 // system thread entry
int fn_8019CB9C(char*, void (*)(void*), void*, char*, int, int, int);   // OSCreateThread
void fn_8019AA28(char*, char*, int);     // OSInitMessageQueue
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
    char* base = fn_8030E528();
    fn_803279A8(0x180000, base, 0xc00000);
    F(char*, s, 4) = base + 0xc00000;
    F(int, s, 0x328) = fn_8019C594();
    char* stack = new char[0x1000];
    F(char*, s, 0xc) = stack;
    fn_8019CB9C(s + 0x10, fn_801AC9EC, s, stack + 0x1000, 0x1000, 1, 1);
    fn_8019AA28(s + 0x35c, s + 0x37c, 2);
    OSResumeThread(s + 0x10);
}
