// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" char* lbl_803D6A44[];         // current view
// The current view's camera (+0xc), 0 without a view.
extern "C" char* fn_8029ACA4(void)
{
    char* v = lbl_803D6A44[0];
    return v ? v + 0xc : 0;
}
