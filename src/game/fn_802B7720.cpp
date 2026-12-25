extern "C" {
extern char lbl_803DAE68[];
void fn_802BEF48(void);
void fn_802B8770(void);
void TexBind__CreateWhite(char*);
}
// Second-stage init of the manager.
extern "C" void fn_802B7720(void)
{
    fn_802BEF48();
    fn_802B8770();
    TexBind__CreateWhite(lbl_803DAE68);
}
