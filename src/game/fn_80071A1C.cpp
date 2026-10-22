extern "C" {
extern int lbl_803C64DC[];
void fn_80071000(void*);
}
// Release the record data and clear the pending-save flag.
extern "C" void fn_80071A1C(void* o)
{
    fn_80071000(o);
    lbl_803C64DC[0] = 0;
}
