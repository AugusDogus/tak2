extern "C" {
extern char lbl_8039D6F0[];
extern int lbl_80404F78;
int fn_8008674C(void*, char*, int);
}
// Register this object's handler table.
extern "C" int fn_800748CC(void* o)
{
    return fn_8008674C(o, lbl_8039D6F0, lbl_80404F78);
}
