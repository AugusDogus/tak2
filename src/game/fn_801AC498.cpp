extern "C" {
extern int lbl_804055BC;
int CInputMgr_Init(void*);
}
extern "C" int Platform__CreateControllers(char* o)
{
    if (!lbl_804055BC) {
        if (!CInputMgr_Init(o + 0x480)) return 0;
        lbl_804055BC = 1;
    }
    return 1;
}
