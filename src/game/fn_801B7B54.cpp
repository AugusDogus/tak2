extern "C" {
extern char* lbl_804055E0; extern int lbl_804055E4; extern char* lbl_804055E8; extern int lbl_804055EC;
extern int lbl_804055F0, lbl_804055F4;
void FileStream__CloseSlot(void*); void Archive__Close(void*); int MemFree(void*);
}
extern "C" void FileStream__ShutdownPools() {
    if (lbl_804055E8) {
        for (int i = 0; i < lbl_804055EC; i++) FileStream__CloseSlot(lbl_804055E8 + i * 0x18);
        MemFree(lbl_804055E8);
        lbl_804055E8 = 0;
    }
    lbl_804055EC = 0;
    lbl_804055F0 = 0;
    if (lbl_804055E0) {
        for (int i = 0; i < lbl_804055E4; i++) Archive__Close(lbl_804055E0 + i * 0x28);
        MemFree(lbl_804055E0);
        lbl_804055E0 = 0;
    }
    lbl_804055E4 = 0;
    lbl_804055F4 = 2;
}
