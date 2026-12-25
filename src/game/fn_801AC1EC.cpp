extern "C" {
int Platform__CreateControllers(void*);
int fn_801AC4E4(void*);
}
extern "C" int fn_801AC1EC(void* o)
{
    if (!Platform__CreateControllers(o)) return 0;
    fn_801AC4E4(o);
    return 1;
}
