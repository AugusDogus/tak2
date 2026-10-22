// Key class: 2 for 99, 1 for 98, else 0.
extern "C" int fn_80071190(void* o, int k)
{
    if (k == 99) return 2;
    return k == 98;
}
