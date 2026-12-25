extern "C" {
void fn_800743A4(void*, int);
int fn_80071CEC(void*);
}
// Last of the three card slots holding a valid save, or -1.
extern "C" int SaveGame__FindLastValidSlot(void* o)
{
    signed char found = -1;
    for (int i = 0; i <= 2; i++) {
        fn_800743A4(o, i);
        if (fn_80071CEC(o) == 0) found = i;
    }
    return found;
}
