extern "C" int Audio__InitializeDriver(void*, int);
extern "C" int fn_801AC4E4(char* o)
{
    if (!Audio__InitializeDriver(o + 0x4e0, 0)) return 0;
    return 1;
}
