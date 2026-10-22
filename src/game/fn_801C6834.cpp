extern "C" {
extern char* lbl_804056A8;               // script blob cursor
int fn_80190E70(const char*);            // strlen
}
// Skip the current record's header and name (padded to 4 bytes).
extern "C" void fn_801C6834(void)
{
    lbl_804056A8 += 8;
    lbl_804056A8 += (fn_80190E70(lbl_804056A8) + 4) & ~3;
}
