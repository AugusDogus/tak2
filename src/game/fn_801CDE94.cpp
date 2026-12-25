extern "C" float fn_801CE028(void*);
extern "C" int Rand__IntInclusive(void* r, int n)
{
    return (int)(fn_801CE028(r) * (float)(n + 1));
}
