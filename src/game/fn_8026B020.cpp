extern "C" {
extern char lbl_803820C8[];              // vtable
void fn_8026B090(char*);                 // fill the 256-entry table
}
// Ctor: vptr after the 0x800-byte table, then fill the table.
extern "C" char* fn_8026B020(char* o)
{
    *(char**)(o + 0x800) = lbl_803820C8;
    fn_8026B090(o);
    return o;
}
